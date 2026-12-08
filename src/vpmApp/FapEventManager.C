// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <list>

#include "vpmApp/FapEventManager.H"
#include "vpmApp/vpmAppUAMap/vpmAppUAMapHandlers/FapUACommandHandler.H"
#include "vpmDB/FmIsRenderedBase.H"
#if FAP_DEBUG > 4
#include "vpmDB/FmAnimation.H"
#include "FFuLib/FFuBase/FFuMDIWindow.H"
#endif


namespace
{
  using FFaViewItems = FapEventManager::FFaViewItems;

  // Selection
  std::list<FFaViewItems>* permSelectedItems = NULL; // behaves as a stack
  FFaViewItem*             tmpSelectedItem = NULL;

  // Views
  FFuMDIWindow* activeWindow = NULL;

  // Fm pointers
  FmAnimation* activeAnimation = NULL;
  FmGraph* loadingGraph = NULL;

  bool isDisconnectingItems = false;

  // Signal
  FFaSwitchBoardConnector signalConnector("FapEventManager");

  //----------------------------------------------------------------------------

  void init()
  {
    permSelectedItems = new std::list<FFaViewItems>();
    permSelectedItems->push_back(FFaViewItems());

    auto&& deselect = [](FmModelMemberBase* item)
    {
      if (FapEventManager::isPermSelected(item))
      {
        isDisconnectingItems = true;
        FapEventManager::permUnselect(item);
        isDisconnectingItems = false;
      }
      if (FapEventManager::isTmpSelected(item))
      {
        isDisconnectingItems = true;
        FapEventManager::tmpSelect(NULL);
        isDisconnectingItems = false;
      }
    };

    FFaSwitchBoard::connect(FmModelMemberBase::getSignalConnector(),
                            FmModelMemberBase::MODEL_MEMBER_DISCONNECTED,
                            new FFaStaticSlot1<FmModelMemberBase*>(deselect));
  }

  //----------------------------------------------------------------------------

  void filterNull(const FFaViewItems& in, FFaViewItems& out)
  {
    out.reserve(in.size());
    for (FFaViewItem* item : in)
      if (item) out.push_back(item);
  }

  //----------------------------------------------------------------------------

  void sendPermSelectionChanged (const FFaViewItems& permSelected,
                                 const FFaViewItems& permSelectedSinceLast,
                                 const FFaViewItems& permUnselectedSinceLast)
  {
    FFaViewItems selected;
    filterNull(permSelected,selected);
    FFaViewItems selectedSinceLast;
    filterNull(permSelectedSinceLast,selectedSinceLast);
    FFaViewItems unselectedSinceLast;
    filterNull(permUnselectedSinceLast,unselectedSinceLast);

#if FAP_DEBUG > 4
    std::cout <<"\nFFaSwitchBoardCall: permanent selection "
              << selected.size() <<"\n  Total:";
    for (FFaViewItem* item : selected)
      std::cout <<" "<< item->getItemName() <<"("<< item->getItemID() <<")";
    std::cout <<"\n  Removed:";
    for (FFaViewItem* item : unselectedSinceLast)
      std::cout <<" "<< item->getItemName() <<"("<< item->getItemID() <<")";
    std::cout <<"\n  Added:";
    for (FFaViewItem* item : selectedSinceLast)
      std::cout <<" "<< item->getItemName() <<"("<< item->getItemID() <<")";
    std::cout << std::endl;
#endif

    FFaSwitchBoardCall(&signalConnector,
                       FapEventManager::PERMSELECTIONCHANGED,
                       selected, selectedSinceLast, unselectedSinceLast);

    FapUACommandHandler::updateAllUICommandsSensitivity();
  }

  //----------------------------------------------------------------------------

  void sendTmpSelectionChanged (FFaViewItem* tmpSelected,
                                FFaViewItem* tmpUnselected,
                                const FFaViewItems& permSelected)
  {
    FFaViewItems selected;
    filterNull(permSelected,selected);

#if FAP_DEBUG > 4
    std::cout <<"\nFFaSwitchBoardCall: temporary selection "<< selected.size();
    if (tmpSelected)
      std::cout <<"\n  Selected:"<< tmpSelected->getItemName()
                <<"("<< tmpSelected->getItemID()<<")";
    if (tmpUnselected)
      std::cout <<"\n  Unselected:"<< tmpUnselected->getItemName()
                <<"("<< tmpUnselected->getItemID()<<")";
    std::cout << std::endl;
#endif

    FFaSwitchBoardCall(&signalConnector,
                       FapEventManager::TMPSELECTIONCHANGED,
                       tmpSelected, tmpUnselected, selected);
  }

  //----------------------------------------------------------------------------

  void sendPermSelectionStackChanged (bool pushed)
  {
#if FAP_DEBUG > 4
    std::cout <<"\nFFaSwitchBoardCall: permanent selection strack "
              << std::boolalpha << pushed << std::endl;
#endif

    FFaSwitchBoardCall(&signalConnector,
                       FapEventManager::PERMSELECTIONSTACKCHANGED,
                       pushed);
  }

  //----------------------------------------------------------------------------

  void highlightRendered (FFaViewItem* item, bool onOff)
  {
    if (!isDisconnectingItems) // don't highlight while disconnecting
      if (FmIsRenderedBase* obj = dynamic_cast<FmIsRenderedBase*>(item); obj)
        obj->highlight(onOff);
  }

  //----------------------------------------------------------------------------

  void highlightCurrentLayer (bool onOff)
  {
    if (!isDisconnectingItems)
      for (FFaViewItem* item : permSelectedItems->back())
        if (FmIsRenderedBase* obj = dynamic_cast<FmIsRenderedBase*>(item); obj)
          obj->highlight(onOff);
  }

  //----------------------------------------------------------------------------

  void addSelectedItems (const FFaViewItems& add, FFaViewItems& added)
  {
    added.clear();
    FFaViewItems& pSel = permSelectedItems->back();
    for (FFaViewItem* item : add)
      // Check if it has been selected already, if not, put it into the array
      if (std::find(pSel.begin(),pSel.end(),item) == pSel.end()) {
        highlightRendered(item,true);
        pSel.push_back(item);
        added.push_back(item);
      }
  }

  //----------------------------------------------------------------------------

  void removeSelectedItems (const FFaViewItems& remove, FFaViewItems& removed)
  {
    removed.clear();
    FFaViewItems& pSel = permSelectedItems->back();
    FFaViewItems::iterator it;
    for (FFaViewItem* item : remove)
      while ((it = std::find(pSel.begin(),pSel.end(),item)) != pSel.end()) {
        highlightRendered(*it,false);
        pSel.erase(it);
        removed.push_back(item);
      }
  }
} // end anonymous namespace ---------------------------------------------------

//----------------------------------------------------------------------------

void FapEventManager::pushPermSelection()
{
  FFaViewItems empty;

  highlightCurrentLayer(false);
  permSelectedItems->push_back(empty);

  sendPermSelectionStackChanged(true);
  sendPermSelectionChanged(permSelectedItems->back(),empty,empty);
}
//----------------------------------------------------------------------------

void FapEventManager::popPermSelection()
{
  if (permSelectedItems->size() <= 1)
    return;

  FFaViewItems empty;

  highlightCurrentLayer(false);
  permSelectedItems->pop_back();
  highlightCurrentLayer(true);

  sendPermSelectionChanged(permSelectedItems->back(),empty,empty);
  sendPermSelectionStackChanged(false);
}
//----------------------------------------------------------------------------

bool FapEventManager::hasStackedSelections()
{
  return permSelectedItems->size() > 1;
}
//----------------------------------------------------------------------------

void FapEventManager::permTotalSelect(const FFaViewItems& total)
{
  FFaViewItems filtered, superfluous, added, removed;
  filterNull(total,filtered);
#if FAP_DEBUG > 4
  if (!filtered.empty())
    std::cout <<"FapEventManager::permTotalSelect("<< filtered.size() <<") "
              << filtered.front()->getItemName() <<" ("
              << filtered.front()->getItemID() <<")"<< std::endl;
#endif

  for (FFaViewItem* item : permSelectedItems->back())
    if (std::find(filtered.begin(),filtered.end(),item) == filtered.end())
      superfluous.push_back(item);

  if (!superfluous.empty())
    removeSelectedItems(superfluous,removed);

  addSelectedItems(filtered,added);

#if FAP_DEBUG > 4
  auto printSelection = [](const FFaViewItems& items, char c)
  {
    std::cout <<"FapEventManager::permTotalSelect("<< c <<"):";
    for (FFaViewItem* item : items)
      if (FmModelMemberBase* obj = dynamic_cast<FmModelMemberBase*>(item); obj)
        std::cout <<" "<< obj->getIdString();
      else if (item)
        std::cout <<" "<< item->getItemName();
    std::cout << std::endl;
  };
  if (!removed.empty()) printSelection(removed,'-');
  if (!added.empty()) printSelection(added,'+');
#endif

  if (!removed.empty() || !added.empty())
    sendPermSelectionChanged(permSelectedItems->back(),added,removed);
}
//----------------------------------------------------------------------------

void FapEventManager::tmpSelect(FFaViewItem* item)
{
  if (item == tmpSelectedItem) return;

  FFaViewItem* ts = tmpSelectedItem;
  tmpSelectedItem = item;
  sendTmpSelectionChanged(tmpSelectedItem,ts,permSelectedItems->back());
}
//----------------------------------------------------------------------------

void FapEventManager::permSelect(FFaViewItem* item, int index, bool replace)
{
  if (!item) return;

#if FAP_DEBUG > 4
  std::cout <<"FapEventManager::permSelect() "
            << item->getItemName() <<" ("
            << item->getItemID() <<")"<< std::endl;
#endif

  FFaViewItems added, removed;
  FFaViewItems& pSel = permSelectedItems->back();
  if (index >= static_cast<int>(pSel.size()))
  {
    // Select item at index, but we may have to
    // pad the selection array to actually reach the index wanted
    if (int npad = index - pSel.size(); npad > 0)
      pSel.insert(pSel.end(),npad,NULL);

    // Put item in place
    added = { item };
    highlightRendered(item,true);
    pSel.push_back(item);
  }
  else if (index >= 0)
  {
    if (replace)
    {
      // Deselect item at index
      removed = { pSel[index] };
      highlightRendered(removed.front(),false);
      pSel.erase(pSel.begin()+index);
    }

    // Select item at index
    added = { item };
    highlightRendered(item,true);
    pSel.insert(pSel.begin()+index,item);
  }
  else if (index == -1)
  {
    // Add item to selection, unless already selected
    added.reserve(1);
    addSelectedItems({ item },added);
  }
  else
  {
    // Add item to selection, nomatter what
    added = { item };
    highlightRendered(item,true);
    pSel.push_back(item);
  }

  if (!added.empty())
    sendPermSelectionChanged(pSel,added,removed);
}
//----------------------------------------------------------------------------

/*!
  Deselects the last object in the selection.
  Does nothing with other instances of the object,
  that might be selected.
*/

void FapEventManager::permUnselectLast()
{
  if (!permSelectedItems->empty())
    FapEventManager::permUnselect(permSelectedItems->back().size()-1);
}


/*!
  Deselects what is stored at index.
  Does not deselect any other instances of the object index points to.
*/

void FapEventManager::permUnselect(int index)
{
  FFaViewItems& pSel = permSelectedItems->back();
  if (index < 0 || index >= (int)pSel.size())
    return;

  // Dehighlight the item to deselect if needed
  highlightRendered(pSel[index],false);

  // Store what was removed, and actually remove item
  FFaViewItems removed = { pSel[index] };
  pSel.erase(pSel.begin()+index);

  // Send signal with changes
  sendPermSelectionChanged(pSel,FFaViewItems(),removed);
}


void FapEventManager::permUnselect(FFaViewItem* item)
{
  if (!item) return;

  FFaViewItems removed;
  removed.reserve(1);

  removeSelectedItems({ item },removed);

  if (!removed.empty())
    sendPermSelectionChanged(permSelectedItems->back(),FFaViewItems(),removed);
}


void FapEventManager::permUnselectAll()
{
#ifdef FAP_DEBUG
  std::cout <<"FapEventManager::permUnselectAll() "
            << permSelectedItems->back().size() << std::endl;
#endif

  FFaViewItems removed;
  std::swap(removed,permSelectedItems->back());
  for (FFaViewItem* item : removed)
    highlightRendered(item,false);

#if FAP_DEBUG > 4
  for (FFaViewItem* item : removed)
    if (FmModelMemberBase* obj = dynamic_cast<FmModelMemberBase*>(item); obj)
      std::cout <<" "<< obj->getIdString();
    else if (item)
      std::cout <<" "<< item->getItemName();
  std::cout << std::endl;
#endif

  if (!removed.empty())
    sendPermSelectionChanged(permSelectedItems->back(),FFaViewItems(),removed);
}
//----------------------------------------------------------------------------

void FapEventManager::getSelection(FFaViewItems& permSelection,
				   FFaViewItem*& tmpSelection)
{
  permSelection = FapEventManager::getPermSelection();
  tmpSelection = FapEventManager::getTmpSelection();
}
//----------------------------------------------------------------------------

void FapEventManager::getLVSelection(std::vector<FFaListViewItem*>& permSelection,
				     FFaListViewItem*& tmpSelection)
{
  permSelection = FapEventManager::getPermLVSelection();
  tmpSelection = FapEventManager::getTmpLVSelection();
}
//----------------------------------------------------------------------------

void FapEventManager::getMMBSelection(std::vector<FmModelMemberBase*>& permSelection,
				      FmModelMemberBase*& tmpSelection)
{
  permSelection = FapEventManager::getPermMMBSelection();
  tmpSelection = FapEventManager::getTmpMMBSelection();
}
//----------------------------------------------------------------------------


/*!
  \note It is assumed that this is the first method invoked after startup,
  which accesses the permSelectedItems stack.
  Therefore, it invokes the init() method and none of the others does it.
*/

FFaViewItems FapEventManager::getPermSelection()
{
  FFaViewItems selection;
  if (!permSelectedItems)
    init();
  else
    filterNull(permSelectedItems->back(),selection);
  return selection;
}
//----------------------------------------------------------------------------

std::vector<FFaListViewItem*> FapEventManager::getPermLVSelection()
{
  FFaViewItems permSelected = FapEventManager::getPermSelection();
  std::vector<FFaListViewItem*> selection;
  selection.reserve(permSelected.size());
  for (FFaViewItem* item : permSelected)
    if (FFaListViewItem* lvitem = dynamic_cast<FFaListViewItem*>(item); lvitem)
      selection.push_back(lvitem);
  return selection;
}
//----------------------------------------------------------------------------

std::vector<FmModelMemberBase*> FapEventManager::getPermMMBSelection()
{
  FFaViewItems permSelected = FapEventManager::getPermSelection();
  std::vector<FmModelMemberBase*> selection;
  selection.reserve(permSelected.size());
  for (FFaViewItem* item : permSelected)
    if (FmModelMemberBase* mmb = dynamic_cast<FmModelMemberBase*>(item); mmb)
      selection.push_back(mmb);
  return selection;
}
//----------------------------------------------------------------------------

FFaViewItem* FapEventManager::getFirstPermSelectedObject()
{
  if (!permSelectedItems->back().empty())
    return permSelectedItems->back().front();
  else
    return NULL;
}
//----------------------------------------------------------------------------

FFaViewItem* FapEventManager::getLastPermSelectedObject()
{
  if (!permSelectedItems->back().empty())
    return permSelectedItems->back().back();
  else
    return NULL;
}
//----------------------------------------------------------------------------

FFaViewItem* FapEventManager::getPermSelectedObject(int index)
{
  if ((int)permSelectedItems->back().size() > index)
    return permSelectedItems->back()[index];
  else
    return NULL;
}
//----------------------------------------------------------------------------

FFaViewItem* FapEventManager::getTmpSelection()
{
  return tmpSelectedItem;
}
//----------------------------------------------------------------------------

FFaListViewItem* FapEventManager::getTmpLVSelection()
{
  return dynamic_cast<FFaListViewItem*>(tmpSelectedItem);
}
//----------------------------------------------------------------------------

FmModelMemberBase* FapEventManager::getTmpMMBSelection()
{
  return dynamic_cast<FmModelMemberBase*>(tmpSelectedItem);
}
//----------------------------------------------------------------------------

bool FapEventManager::isPermSelected(FFaViewItem* item)
{
  if (!item) return false;

  const FFaViewItems& permSel = permSelectedItems->back();
  return std::find(permSel.begin(),permSel.end(),item) != permSel.end();
}
//----------------------------------------------------------------------------

bool FapEventManager::isTmpSelected(FFaViewItem* item)
{
  if (!item) return false;

  return (item == tmpSelectedItem);
}
//----------------------------------------------------------------------------

bool FapEventManager::isObjectOfTypeSelected(int typeID)
{
  FmModelMemberBase* mmb = dynamic_cast<FmModelMemberBase*>(tmpSelectedItem);
  if (mmb)
    return mmb->isOfType(typeID);

  for (FFaViewItem* item : permSelectedItems->back())
    if ((mmb = dynamic_cast<FmModelMemberBase*>(item)) && mmb->isOfType(typeID))
      return true;

  return false;
}
//----------------------------------------------------------------------------

void FapEventManager::setActiveWindow(FFuMDIWindow* active)
{
  if (active == activeWindow) return;

#if FAP_DEBUG > 4
  std::cout <<"\nFFaSwitchBoardCall: active window";
  if (active)
    std::cout <<" "<< active->getName();
  std::cout << std::endl;
#endif
  FFuMDIWindow* prevActive = activeWindow;
  activeWindow = active;

  FFaSwitchBoardCall(&signalConnector, ACTIVEWINDOWCHANGED,
                     activeWindow, prevActive);
}

FFuMDIWindow* FapEventManager::getActiveWindow()
{
  return activeWindow;
}

//----------------------------------------------------------------------------

void FapEventManager::setActiveAnimation(FmAnimation* animation)
{
  if (animation == activeAnimation) return;

#if FAP_DEBUG > 4
  std::cout <<"\nFFaSwitchBoardCall: active animation";
  if (animation)
    std::cout <<" "<< animation->getIdString(true);
  std::cout << std::endl;
#endif
  FmAnimation* prevActive = activeAnimation;
  activeAnimation = animation;

  FFaSwitchBoardCall(&signalConnector, ACTIVEANIMATIONCHANGED,
                     activeAnimation, prevActive);
}

FmAnimation* FapEventManager::getActiveAnimation()
{
  return activeAnimation;
}
//----------------------------------------------------------------------------

void FapEventManager::setLoadingGraph(FmGraph* graph)
{
  loadingGraph = graph;
}

FmGraph* FapEventManager::getLoadingGraph()
{
  return loadingGraph;
}
//----------------------------------------------------------------------------

int FapEventManager::getNumPermSelected()
{
  return permSelectedItems->back().size();
}

bool FapEventManager::hasPermSelection()
{
  return !permSelectedItems->empty();
}

bool FapEventManager::hasTmpSelection()
{
  return tmpSelectedItem != NULL;
}
//----------------------------------------------------------------------------

FFaSwitchBoardConnector* FapEventManager::getSignalConnector()
{
  return &signalConnector;
}
