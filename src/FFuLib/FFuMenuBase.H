// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#ifndef FFU_MENU_BASE_H
#define FFU_MENU_BASE_H

#include "FFuLib/FFuBase/FFuComponentBase.H"
#include "FFaLib/FFaDynCalls/FFaDynCB.H"
#include <map>

class FFuaCmdItem;


class FFuMenuBase : virtual public FFuComponentBase
{
public:
  //! \brief Adds entries (separators, regular items, other menus) to this menu.
  //! \details If \a item is a FFuaCmdHeaderItem, a popup menu is created
  //! and parented to *this. Regular and header items are book-kept and must
  //! not be deleted as long as their parent menu exists.
  //! A menu bar views only text.
  //! A popup menu views pixmap and text:
  //! pixmap+text -> icon(small pixmap) and text, pixmap only -> (big)pixmap.
  virtual bool insertCmdItem(FFuaCmdItem* item) = 0;

  //! \brief Updates the sensitivity or toggle status of \a item.
  virtual void updateCmdItem(FFuaCmdItem* item, bool sensitivity) = 0;

  //! \brief Clears the menu.
  void deleteItems();

  // Invoked both for toggle and nontoggle items
  void setCommonCB(const FFaDynCB1<FFuaCmdItem*>& cb) { commonCB = cb; }
  void invokeCommonCB(FFuaCmdItem* item) { commonCB.invoke(item); }
  void setCmdItemToggled(FFuaCmdItem* item, bool toggle);

protected:
  virtual void insertSeparator() = 0;
  virtual void setItemSensitivity(int,bool) {}
  virtual void setItemToggled(int,bool) {}

  virtual int  basicNewItem(FFuaCmdItem* item, FFuMenuBase* menu = NULL) = 0;
  virtual void basicDeleteItems() = 0;

  //! \brief Inserts a command into #cmdItems.
  bool insertCmd(int id, FFuaCmdItem* cmd);
  //! \brief Returns the key of the \a item in the #cmdItems map.
  int findCmdItem(FFuaCmdItem* item) const;
  //! \brief Returns the FFuaCmdItem with the unique key \a id in #cmdItems.
  FFuaCmdItem* findCmdItem(int id) const;

  //! \brief Inserts a sub-menu into #submenus.
  bool insertMenu(int id, FFuMenuBase* menu);
  //! \brief Returns the menu with the unique key \a id in #submenus.
  FFuMenuBase* findMenu(int id) const;
  //! \brief Returns a const reference to the sub-menus for external traverasal.
  const std::map<int,FFuMenuBase*>& getSubmenus() const { return submenus; }

private:
  std::map<int,FFuaCmdItem*> cmdItems; //!< Command container of this menu
  std::map<int,FFuMenuBase*> submenus; //!< Sub-menu container of this menu

  FFaDynCB1<FFuaCmdItem*> commonCB;
};

#endif
