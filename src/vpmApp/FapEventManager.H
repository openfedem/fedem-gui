// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#ifndef FAP_EVENT_MANAGER_H
#define FAP_EVENT_MANAGER_H

#include "FFaLib/FFaDynCalls/FFaSwitchBoard.H"
#include <vector>

class FFaViewItem;
class FFaListViewItem;
class FFuMDIWindow;
class FmModelMemberBase;
class FmAnimation;
class FmGraph;


namespace FapEventManager
{
  enum Signal {
    PERMSELECTIONCHANGED,
    TMPSELECTIONCHANGED,
    PERMSELECTIONSTACKCHANGED,
    ACTIVEWINDOWCHANGED,
    ACTIVEANIMATIONCHANGED
  };

  using FFaViewItems = std::vector<FFaViewItem*>;

  // Selection stacking.
  // Pushing and poping of selections always gives a selection-changed signal
  // with the new selection, but with empty selected/unselected since the last.
  void pushPermSelection();
  void popPermSelection();
  bool hasStackedSelections();

  // Selection.
  // Cannot guarantee that permSelection will get same order as total.
  // If that is important use the permSelect() method.
  void permTotalSelect(const FFaViewItems& total);
  inline void permTotalSelect(FFaViewItem* total)
  { permTotalSelect(FFaViewItems(1,total)); }

  // Object is appended to permSelection, if it's not already selected
  void permSelect(FFaViewItem* item, int index = -1, bool replace = true);
  inline void permSelectInsert(FFaViewItem* item, int index)
  { permSelect(item, index, false); }
  // Object is appended to permSelection, whatsoever
  inline void permAddSelect(FFaViewItem* item)
  { permSelect(item,-2); }

  void permUnselect(FFaViewItem* item);
  void permUnselect(int index);
  void permUnselectLast(); // most meaningful when used in comp with permSelect
  void permUnselectAll();

  void tmpSelect(FFaViewItem* item);

  void getSelection(FFaViewItems& permSelection, FFaViewItem*& tmpSelection);
  void getLVSelection(std::vector<FFaListViewItem*>& permSelection,
                      FFaListViewItem*& tmpSelection);
  void getMMBSelection(std::vector<FmModelMemberBase*>& permSelection,
                       FmModelMemberBase*& tmpSelection);

  FFaViewItems getPermSelection();
  std::vector<FFaListViewItem*> getPermLVSelection();
  std::vector<FmModelMemberBase*> getPermMMBSelection();

  FFaViewItem* getLastPermSelectedObject();
  FFaViewItem* getPermSelectedObject(int index);
  FFaViewItem* getFirstPermSelectedObject();

  int getNumPermSelected();

  FFaViewItem* getTmpSelection();
  FFaListViewItem* getTmpLVSelection();
  FmModelMemberBase* getTmpMMBSelection();

  bool isPermSelected(FFaViewItem* item);
  bool isTmpSelected(FFaViewItem* item);
  bool isObjectOfTypeSelected(int typeID);

  bool hasPermSelection();
  bool hasTmpSelection();

  void setActiveWindow(FFuMDIWindow* active);
  FFuMDIWindow* getActiveWindow();

  void setLoadingGraph(FmGraph* graph);
  FmGraph* getLoadingGraph();

  void setActiveAnimation(FmAnimation* animation);
  FmAnimation* getActiveAnimation();

  FFaSwitchBoardConnector* getSignalConnector();
}


////////////////////////////////////////////////////////////////////////////////
// Template based signal receivers

template <class T>
class FapPermSelChangedReceiver : public FFaSwitchBoardConnector
{
  using FFaViewItems = FapEventManager::FFaViewItems;

public:
  FapPermSelChangedReceiver(T* owner) : FFaSwitchBoardConnector(owner->getTypeIDName()), myOwner(owner)
  {
    FFaSwitchBoard::connect(FapEventManager::getSignalConnector(),
                            FapEventManager::PERMSELECTIONCHANGED,
                            new FFaSlot3<FapPermSelChangedReceiver<T>,FFaViewItems,FFaViewItems,FFaViewItems>
                            (this,&FapPermSelChangedReceiver<T>::onChanged));
  }
  virtual ~FapPermSelChangedReceiver()
  {
    FFaSwitchBoard::removeAllOwnerConnections(this);
  }
private:
  void onChanged(FFaViewItems totalSelection, FFaViewItems selectedSinceLast, FFaViewItems unselectedSinceLast)
  { myOwner->onPermSelectionChanged(totalSelection,selectedSinceLast,unselectedSinceLast); }
private:
  T* myOwner;
};


template <class T>
class FapTmpSelChangedReceiver : public FFaSwitchBoardConnector
{
  using FFaViewItems = std::vector<FFaViewItem*>;

public:
  FapTmpSelChangedReceiver(T* owner) : FFaSwitchBoardConnector(owner->getTypeIDName()), myOwner(owner)
  {
    FFaSwitchBoard::connect(FapEventManager::getSignalConnector(),
                            FapEventManager::TMPSELECTIONCHANGED,
                            new FFaSlot3<FapTmpSelChangedReceiver<T>,FFaViewItem*,FFaViewItem*,FFaViewItems>
                            (this,&FapTmpSelChangedReceiver<T>::onChanged));
  }
  virtual ~FapTmpSelChangedReceiver()
  {
    FFaSwitchBoard::removeAllOwnerConnections(this);
  }
private:
  void onChanged(FFaViewItem* tmpSelected, FFaViewItem* tmpUnselected, FFaViewItems totalSelection)
  { myOwner->onTmpSelectionChanged(tmpSelected,tmpUnselected,totalSelection); }
private:
  T* myOwner;
};


template <class T>
class FapPermSelStackChangedReceiver : public FFaSwitchBoardConnector
{
public:
  FapPermSelStackChangedReceiver(T* owner) : FFaSwitchBoardConnector(owner->getTypeIDName()), myOwner(owner)
  {
    FFaSwitchBoard::connect(FapEventManager::getSignalConnector(),
                            FapEventManager::PERMSELECTIONSTACKCHANGED,
                            new FFaSlot1<FapPermSelStackChangedReceiver<T>,bool>
                            (this,&FapPermSelStackChangedReceiver<T>::onChanged));
  }
  virtual ~FapPermSelStackChangedReceiver()
  {
    FFaSwitchBoard::removeAllOwnerConnections(this);
  }
private:
  void onChanged(bool pushed) { myOwner->onPermSelectionStackChanged(pushed); }
private:
  T* myOwner;
};


template <class T>
class FapActiveWinChangedReceiver : public FFaSwitchBoardConnector
{
public:
  FapActiveWinChangedReceiver(T* owner) : FFaSwitchBoardConnector(owner->getTypeIDName()), myOwner(owner)
  {
    FFaSwitchBoard::connect(FapEventManager::getSignalConnector(),
                            FapEventManager::ACTIVEWINDOWCHANGED,
                            new FFaSlot2<FapActiveWinChangedReceiver<T>,FFuMDIWindow*,FFuMDIWindow*>
                            (this,&FapActiveWinChangedReceiver<T>::onChanged));
  }
  virtual ~FapActiveWinChangedReceiver()
  {
    FFaSwitchBoard::removeAllOwnerConnections(this);
  }
private:
  void onChanged(FFuMDIWindow* newActive, FFuMDIWindow* prevActive)
  { myOwner->onActiveWindowChanged(newActive,prevActive); }
private:
  T* myOwner;
};


template <class T>
class FapActiveAnimationChangedReceiver : public FFaSwitchBoardConnector
{
public:
  FapActiveAnimationChangedReceiver(T* owner) : FFaSwitchBoardConnector(owner->getTypeIDName()), myOwner(owner)
  {
    FFaSwitchBoard::connect(FapEventManager::getSignalConnector(),
                            FapEventManager::ACTIVEANIMATIONCHANGED,
                            new FFaSlot2<FapActiveAnimationChangedReceiver<T>,FmAnimation*,FmAnimation*>
                            (this,&FapActiveAnimationChangedReceiver<T>::onChanged));
  }
  virtual ~FapActiveAnimationChangedReceiver()
  {
    FFaSwitchBoard::removeAllOwnerConnections(this);
  }
private:
  void onChanged(FmAnimation* newActive, FmAnimation* prevActive)
  { myOwner->onActiveAnimationChanged(newActive,prevActive); }
private:
  T* myOwner;
};

#endif
