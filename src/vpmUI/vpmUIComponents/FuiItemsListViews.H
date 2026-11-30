// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#ifndef FUI_ITEMS_LIST_VIEWS_H
#define FUI_ITEMS_LIST_VIEWS_H

#include "vpmUI/vpmUIComponents/FuiItemsListView.H"


class FuiSimModelListView : virtual public FuiItemsListView
{
protected:
  void initWidgets();
};


class FuiResultListView : virtual public FuiItemsListView
{
protected:
  void initWidgets();
};


class FuiRDBListView : virtual public FuiItemsListView
{
protected:
  void initWidgets();
};


class FuiSimModelRDBListView : virtual public FuiItemsListView
{
protected:
  void initWidgets();
};


class FuiCrossSectionListView : virtual public FuiItemsListView
{
protected:
  void initWidgets();
};


class FuiMaterialListView : virtual public FuiItemsListView
{
protected:
  void initWidgets();
};

#endif
