// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#include "FFuLib/FFuListView.H"
#include "FFuLib/FFuListViewItem.H"
#include "FFuLib/FFuPopUpMenu.H"
#include "FFuLib/FFuAuxClasses/FFuaIdentifiers.H"
#ifdef FFU_DEBUG
#include "FFuLib/FFuAuxClasses/FFuaCmdItem.H"
#include <iostream>
#endif

//----------------------------------------------------------------------------

void FFuListView::permTotSelectListItems(const FFuListViewItems& totalSel,
                                         bool notify)
{
  this->clearListSelection(notify);

  if (this->isSglSelectionMode() && totalSel.size() > 1)
  {
    // This may happen happen if multiple items are selected in a list view
    // allowing for it, also are present in another view which only allow
    // single selection. In that case, select only the first item.
    this->permSelectListItem(totalSel.front(),true,notify);
  }
  else
  {
    if (this->tmpSelected)
      this->permSelectedDuringTmpSelection = totalSel;

    for (FFuListViewItem* item : totalSel)
      this->permSelectListItem(item,true,notify);
  }
}
//----------------------------------------------------------------------------

FFuListViewItem* FFuListView::getListItemBefore(FFuListViewItem* itemsParent,
                                                int itemsListPosition) const
{
  if (itemsListPosition < 1) return NULL;

  FFuListViewItem* item;
  FFuListViewItem* last = NULL;

  if (itemsParent)
    item = itemsParent->getFirstChildItem();
  else
    item = this->getFirstChildItem();

  for (int pos = 0; item; pos++)
    if (pos+1 == itemsListPosition)
      return item;
    else {
      last = item;
      item = item->getNextSiblingItem();
    }

  return last;
}
//----------------------------------------------------------------------------

FFuListViewItems FFuListView::getListChildren(FFuListViewItem* parent) const
{
  FFuListViewItems items;
  FFuListViewItem* item;

  if (parent)
    item = parent->getFirstChildItem();
  else
    item = this->getFirstChildItem();

  while (item) {
    items.push_back(item);
    item = item->getNextSiblingItem();
  }

  return items;
}
//----------------------------------------------------------------------------

FFuListViewItems FFuListView::getAllListChildren(FFuListViewItem* parent) const
{
  FFuListViewItems items;
  auto findAllDescendants = [&items](FFuListViewItem* parent)
  {
    // traversing the tree
    for (FFuListViewItem* item = parent->getFirstChildItem(); item;) {
      items.push_back(item);
      if (FFuListViewItem* firstChild = item->getFirstChildItem(); firstChild)
        item = firstChild;
      else if (FFuListViewItem* nextSib = item->getNextSiblingItem(); nextSib)
        item = nextSib;
      else {
	while ((item=item->getParentItem()) &&
	       item != parent &&
	       !item->getNextSiblingItem());
	if (item && item != parent)
	  item = item->getNextSiblingItem();
	else
	  item = NULL;
      }
    }
  };

  if (parent)
    findAllDescendants(parent);
  else
    for (FFuListViewItem* item = this->getFirstChildItem();
         item; item = item->getNextSiblingItem())
    {
      items.push_back(item);
      findAllDescendants(item);
    }

  return items;
}
//----------------------------------------------------------------------------

void FFuListView::deleteListItem(FFuListViewItem* item)
{
  if (!item) return;

  bool wasblocked = this->areLibSignalsBlocked();
  if (!wasblocked) this->blockLibSignals(true);

  delete item; // takes also all children 

  if (!wasblocked) this->blockLibSignals(false);
}
//----------------------------------------------------------------------------

void FFuListView::onPermSelectionChanged()
{
  this->permSelectionChangedEvent();
  this->permSelectionChangedCB.invoke();
}
//----------------------------------------------------------------------------

void FFuListView::onTmpSelectionChanged(FFuListViewItem* listItem)
{ 
  this->tmpSelectionChangedEvent(listItem);
  this->tmpSelectionChangedCB.invoke(listItem);
}
//----------------------------------------------------------------------------

void FFuListView::onListItemOpened(FFuListViewItem* listItem,bool open)
{
  this->listItemOpenedEvent(listItem,open);
  this->itemExpandedCB.invoke(listItem,open);
}
//----------------------------------------------------------------------------

void FFuListView::onListItemToggled(FFuListViewItem* listItem,int toggle)
{
  this->listItemToggledEvent(listItem,toggle);
  this->itemToggledCB.invoke(listItem,toggle);
}
//----------------------------------------------------------------------------

void FFuListView::executePopUp(FFuListViewItem* rMBItem)
{
  if (!rMBItem) {
    // nonitem pick gives an empty permsel change from this listview
    this->clearListSelection(false);
    this->onPermSelectionChanged();
  }
  else if (!rMBItem->isItemSelected()) {
    this->tmpSelectListItem(rMBItem,false);
    return;
  }

  // Build menu and execute at current cursor location
  this->rightMousePressed(rMBItem);
  this->IAmRMBCreating = true;
#ifdef FFU_DEBUG
  if (FFuaCmdItem* id = popUpMenu->executeAtCursorPos(true); id)
    std::cout <<"FFuListView::executePopUp(): "<< id->getText() << std::endl;
#else
  popUpMenu->executeAtCursorPos(false);
#endif
  this->IAmRMBCreating = false;
}
//----------------------------------------------------------------------------

void FFuListView::tmpSelectListItem(FFuListViewItem* item, bool)
{
  if (!item || item == this->tmpSelected)
    return;

  FFuListViewItems realSelected = this->getSelectedListItems();

  this->onTmpSelectionChanged(item);
  this->permTotSelectListItems({item});
  this->tmpSelected = item;

  // Build menu and execute at current cursor location
  this->rightMousePressed(item);
  this->IAmRMBCreating = true;
#ifdef FFU_DEBUG
  if (FFuaCmdItem* id = popUpMenu->executeAtCursorPos(true); id)
    std::cout <<"FFuListView::executePopUp(tmp): "<< id->getText() << std::endl;
#else
  popUpMenu->executeAtCursorPos(false);
#endif
  this->IAmRMBCreating = false;

  this->tmpSelected = NULL;
  this->onTmpSelectionChanged(NULL);

  if (!permSelectedDuringTmpSelection.empty()) {
    this->permTotSelectListItems(permSelectedDuringTmpSelection);
    this->permSelectedDuringTmpSelection.clear();
  }
  else
    this->permTotSelectListItems(realSelected);
}
//----------------------------------------------------------------------------
