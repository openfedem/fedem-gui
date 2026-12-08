// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#ifndef FFU_POP_UP_MENU_H
#define FFU_POP_UP_MENU_H

#include "FFuLib/FFuMenuBase.H"


class FFuPopUpMenu : virtual public FFuMenuBase
{
public:
  virtual FFuaCmdItem* executeAtCursorPos(bool findCmd = false) = 0;
};

#endif
