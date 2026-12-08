// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#include "FFuLib/FFuMenuBase.H"


void FFuMenuBase::deleteItems()
{
  this->basicDeleteItems();
  cmdItems.clear();
  submenus.clear();
}


bool FFuMenuBase::insertCmd(int id, FFuaCmdItem* item)
{
  return cmdItems.emplace(id,item).second;
}


void FFuMenuBase::setCmdItemToggled(FFuaCmdItem* item, bool toggle)
{
  this->setItemToggled(this->findCmdItem(item),toggle);
}


FFuaCmdItem* FFuMenuBase::findCmdItem(int id) const
{
  std::map<int,FFuaCmdItem*>::const_iterator it = cmdItems.find(id);
  return it == cmdItems.end() ? NULL : it->second;
}

int FFuMenuBase::findCmdItem(FFuaCmdItem* item) const
{
  for (const std::pair<const int,FFuaCmdItem*>& id : cmdItems)
    if (id.second == item) return id.first;

  return 0;
}


bool FFuMenuBase::insertMenu(int id, FFuMenuBase* menu)
{
  return submenus.emplace(id,menu).second;
}


FFuMenuBase* FFuMenuBase::findMenu(int id) const
{
  std::map<int,FFuMenuBase*>::const_iterator it = submenus.find(id);
  return it == submenus.end() ? NULL : it->second;
}
