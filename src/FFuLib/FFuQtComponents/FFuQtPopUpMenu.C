// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

/*!
  \file FFuQtPopUpMenu.C
  \brief Qt implementation of a popup menu.
  \details The menu is modal when it executes.
  \author Jacob Storen
  \date 22 Feb 1998
*/

#include "FFuLib/FFuQtComponents/FFuQtPopUpMenu.H"
#include "FFuLib/FFuAuxClasses/FFuQtAuxClasses/FFuaQtPixmapCache.H"
#include "FFuLib/FFuAuxClasses/FFuaCmdItem.H"
#ifdef FFU_DEBUG
#include <iostream>
#endif


void FFuQtAction::activated()
{
  menu->invokeCommonCB(item);
  item->invokeActivatedCB();
}


void FFuQtAction::toggled()
{
  if (item->getToggleBehaveAsRadio() && item->getToggled())
    return;

  menu->invokeCommonCB(item);
  bool newtoggled = !item->getToggled();
  item->setToggled(newtoggled);
  menu->setCmdItemToggled(item,item->getToggled());
  item->invokeToggledCB(newtoggled);
}


FFuQtPopUpMenu::FFuQtPopUpMenu(QWidget* parent) : QMenu(parent)
{
  this->setWidget(this);
}


FFuaCmdItem* FFuQtPopUpMenu::executeAtCursorPos(bool findCmd)
{
  if (this->isEmpty())
    return NULL;

  QAction* action = this->exec(QCursor::pos());
  if (!action)
  {
#ifdef FFU_DEBUG
    std::cerr <<" *** FFuQtPopUpMenu::executeAtCursorPos(): No action at "
              << QCursor::pos().x() <<" "<< QCursor::pos().y() << std::endl;
#endif
  }
  else if (findCmd)
  {
    // Find the FFuaCmdItem associated with this action
    if (FFuaCmdItem* item = this->findCmdItem(action); item)
      return item;

#ifdef FFU_DEBUG
    std::cerr <<" *** FFuQtPopUpMenu::executeAtCursorPos(): The action \""
              << action->text().toStdString() <<"\" does not belong here.";
    for (QAction* a : this->actions())
      std::cerr <<"\n\t"<< a->text().toStdString();
    std::cerr << std::endl;
#endif
  }
  return NULL;
}


FFuaCmdItem* FFuQtPopUpMenu::findCmdItem(QAction* action) const
{
  if (int actionId = 1+this->actions().indexOf(action); actionId > 0)
    return this->FFuMenuBase::findCmdItem(actionId);

  // Check the sub-menus, if any
  for (const std::pair<const int,FFuMenuBase*>& pm : this->getSubmenus())
    if (FFuQtPopUpMenu* menu = dynamic_cast<FFuQtPopUpMenu*>(pm.second); menu)
      if (FFuaCmdItem* item = menu->findCmdItem(action); item)
        return item;

  return NULL;
}


int FFuQtPopUpMenu::basicNewItem(FFuaCmdItem* item, FFuMenuBase* menu)
{
  QMenu* qMenu = dynamic_cast<QMenu*>(menu);
  QAction* action = NULL;

  if (item->hasIcon() && !item->getText().empty())
  {
    // px + text
    QIcon* ic;
    if (item->getBigIcon()) {
      ic = new QIcon(FFuaQtPixmapCache::getPixmap(item->getBigIcon()));
      if (item->getSmallIcon())
        ic->addPixmap(FFuaQtPixmapCache::getPixmap(item->getSmallIcon()));
    }
    else if (item->getSmallIcon())
      ic = new QIcon(FFuaQtPixmapCache::getPixmap(item->getSmallIcon()));
    else
      ic = new QIcon();
    if (qMenu)
    {
      qMenu->setIcon(*ic);
      qMenu->setTitle(item->getText().c_str());
      action = this->addMenu(qMenu);
    }
    else
      action = this->addAction(*ic,item->getText().c_str());
    delete ic;
  }
  else if (item->getPixmap())
  {
    // px only
    QIcon icon(FFuaQtPixmapCache::getPixmap(item->getPixmap()));
    if (qMenu)
    {
      qMenu->setIcon(icon);
      action = this->addMenu(qMenu);
    }
    else
      action = this->addAction(icon,"");
  }
  else if (qMenu)
  {
    // text only or neither text nor px
    if (!item->getText().empty())
      qMenu->setTitle(item->getText().c_str());
    action = this->addMenu(qMenu);
  }
  else if (!item->getText().empty())
    action = this->addAction(item->getText().c_str());
  else
    return -1;

  myActions.push_back(new FFuQtAction(this,item));

  if (item->getAccelKey())
    action->setShortcut(item->getAccelKey());

  action->setEnabled(item->getSensitivity());

  if (item->getToggleAble()) {
    action->setChecked(item->getToggled());
    QObject::connect(action, SIGNAL(triggered()), myActions.back(), SLOT(toggled()));
  }
  else
    QObject::connect(action, SIGNAL(triggered()), myActions.back(), SLOT(activated()));

  return this->actions().size();
}


void FFuQtPopUpMenu::basicDeleteItems()
{
  this->clear();

  for (FFuQtAction* p : myActions)
    delete p;
  myActions.clear();
}


void FFuQtPopUpMenu::insertSeparator()
{
  this->addSeparator();
}


void FFuQtPopUpMenu::setItemSensitivity(int id, bool sensitive)
{
  if (id > 0 && id <= this->actions().size())
    this->actions().at(id-1)->setEnabled(sensitive);
}


void FFuQtPopUpMenu::setItemToggled(int id, bool toggle)
{
  if (id > 0 && id <= this->actions().size())
    this->actions().at(id-1)->setChecked(toggle);
}
