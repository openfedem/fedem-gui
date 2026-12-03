// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#include "FFuLib/FFuQtComponents/FFuQtMenuBase.H"
#include "FFuLib/FFuQtComponents/FFuQtPopUpMenu.H"
#include "FFuLib/FFuAuxClasses/FFuaCmdItem.H"


bool FFuQtMenuBase::insertCmdItem(FFuaCmdItem* item)
{
  int id = 0;
  if (FFuaCmdHeaderItem* head = dynamic_cast<FFuaCmdHeaderItem*>(item); head)
  {
    FFuMenuBase* menu = new FFuQtPopUpMenu(dynamic_cast<QWidget*>(this));
    if ((id = this->basicNewItem(item,menu)) > 0 && this->insertMenu(id,menu))
      for (FFuaCmdItem* child : head->getChildren())
        menu->insertCmdItem(child);
  }
  else if (item)
    id = this->basicNewItem(item);
  else
    this->insertSeparator();

  return id > 0 ? this->insertCmd(id,item) : (id == 0);
}


void FFuQtMenuBase::updateCmdItem(FFuaCmdItem* item, bool sensitivity)
{
  if (FFuaCmdHeaderItem* head = dynamic_cast<FFuaCmdHeaderItem*>(item); head)
  {
    if (FFuMenuBase* menu = this->findMenu(this->findCmdItem(item)); menu)
      for (FFuaCmdItem* child : head->getChildren())
        if (child)
          menu->updateCmdItem(child,sensitivity);
  }
  else if (sensitivity)
    this->setItemSensitivity(this->findCmdItem(item), item->getSensitivity());
  else if (item->getToggleAble())
    this->setItemToggled(this->findCmdItem(item), item->getToggled());
}
