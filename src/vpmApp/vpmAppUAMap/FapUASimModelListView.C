// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#include <iostream>

#include "vpmApp/vpmAppUAMap/FapUASimModelListView.H"
#include "vpmApp/vpmAppCmds/FapFunctionCmds.H"
#include "vpmApp/FapLicenseManager.H"
#include "vpmUI/vpmUIComponents/FuiItemsListView.H"
#include "vpmUI/Icons/FuiIconPixmaps.H"
#include "FFuLib/FFuAuxClasses/FFuaCmdItem.H"

#include "vpmDB/FmDB.H"
#include "vpmDB/FmBeam.H"
#include "vpmDB/FmPart.H"
#include "vpmDB/FmTriad.H"
#include "vpmDB/FmCamJoint.H"
#include "vpmDB/FmRingStart.H"
#include "vpmDB/FmBladeProperty.H"
#include "vpmDB/FmSimulationEvent.H"
#include "vpmDB/FmElementGroupProxy.H"
#include "vpmDB/FmStructAssembly.H"
#include "vpmDB/FmTurbine.H"
#include "vpmDB/FmRiser.H"
#include "vpmDB/FmSoilPile.H"
#include "FFaLib/FFaCmdLineArg/FFaCmdLineArg.H"
#include "FFaLib/FFaString/FFaStringExt.H"


//----------------------------------------------------------------------------

FapUASimModelListView::FapUASimModelListView(FuiItemsListView* ui)
  : FapUAItemsListView(ui), FapUAModMemListView(ui)
{
  this->automUpdateParentsPresence = true;
  this->maintainSorting = true;
  this->debugMode = false;
  FFaCmdLineArg::instance()->getValue("debug",this->debugMode);
}
//----------------------------------------------------------------------------

bool FapUASimModelListView::verifyItem(FFaListViewItem* item)
{
  if (!item) return false;

  if (!this->FapUAModMemListView::verifyItem(item))
    return false;

#ifdef LV_DEBUG
  reportItem(item,"FapUASimModelListView::verifyItem: ");
#endif

  FmModelMemberBase* mmb = dynamic_cast<FmModelMemberBase*>(item);
  if (!mmb) return false;

  // Check the most likely leaf type first
  if (mmb->isOfType(FmSimulationModelBase::getClassTypeID()))
    return ((FmSimulationModelBase*)mmb)->isListable();

  else if (mmb->isOfType(FmSubAssembly::getClassTypeID()))
    return ((FmSubAssembly*)mmb)->isListable();

  else if (mmb->isOfType(FmSimulationEvent::getClassTypeID()))
    return true;

  else if (mmb->isOfType(FmRingStart::getClassTypeID()))
  {
    // Headers
    int memberClassType = ((FmRingStart*)mmb)->getRingMemberType();
    if (memberClassType == FmElementGroupProxy::getClassTypeID())
      return false; // don't want the Element Group header

    if (memberClassType == FmMathFuncBase::getClassTypeID()) {
      std::vector<FFaListViewItem*> children;
      this->getChildren(item,children);
      for (FFaListViewItem* child : children)
	if (this->verifyItem(child))
	  return true;
      return false;
    }

    // Check for sub-headers
    const std::vector<FmRingStart*>& subheaders = ((FmRingStart*)mmb)->getChildren();

    if (!subheaders.empty()) {
      for (FmRingStart* head : subheaders)
	if (this->verifyItem(head))
	  return true;
    }

    else if (mmb->getNext()->isOfType(FmSimulationModelBase::getClassTypeID()) ||
	     memberClassType == FmSimulationEvent::getClassTypeID() ||
	     memberClassType == FmSubAssembly::getClassTypeID()) {
      // Check for leafs
      std::vector<FmModelMemberBase*> items;
      ((FmRingStart*)mmb)->getModelMembers(items);
      for (FmModelMemberBase* obj : items)
        if (this->verifyItem(obj))
          return true;
    }
  }

  return false;
}
//----------------------------------------------------------------------------

bool FapUASimModelListView::isHeaderOkAsLeaf(FFaListViewItem* item) const
{
  return dynamic_cast<FmPart*>(item) ? true : false;
}
//----------------------------------------------------------------------------

FFaListViewItem* FapUASimModelListView::getParent(FFaListViewItem* item,
						  const std::vector<int>& assID) const
{
#ifdef LV_DEBUG
  reportItem(item,"FapUASimModelListView::getParent: ");
#endif

  FmModelMemberBase* mmb = dynamic_cast<FmModelMemberBase*>(item);
  if (!mmb) return NULL;

  FFaListViewItem* parent = NULL;
  if (mmb->isOfType(FmRingStart::getClassTypeID()))
  {
    parent = ((FmRingStart*)mmb)->getParent();
    if (!parent && !assID.empty())
      if ((parent = (FmModelMemberBase*)mmb->getParentAssembly()))
        if (assID.back() != parent->getItemID())
        {
          std::cerr <<"ERROR: Assembly topology inconsistency detected!"<< std::endl;
          parent = NULL;
        }
  }
  else if (mmb->isOfType(FmElementGroupProxy::getClassTypeID()))
    parent = ((FmElementGroupProxy*)mmb)->getOwner();
  else if (mmb->isOfType(FmMathFuncBase::getClassTypeID()))
  {
    FmRingStart* head = FmDB::getHead(FmMathFuncBase::getClassTypeID(),assID);
    if (head) parent = head->searchFuncHead(((FmMathFuncBase*)mmb)->getFunctionUse());
  }
  else
  {
    FmRingStart* head = FmDB::getHead(mmb->getTypeID(),assID);
    if (head && head->getRingMemberType() == FmSubAssembly::getClassTypeID())
      // Skip the Assemblies header, moving one level up
      parent = this->getParent(head,assID);
    else
      parent = head;
  }

#ifdef LV_DEBUG
  reportItem(parent,"                               -> ");
#endif
  return parent;
}
//----------------------------------------------------------------------------

void FapUASimModelListView::getChildren(FFaListViewItem* parent,
					std::vector<FFaListViewItem*>& children) const
{
#ifdef LV_DEBUG
  reportItem(parent,"FapUASimModelListView::getChildren: ");
#endif

  if (!parent) {

    // Top headers
    for (const std::pair<const int,FmRingStart*>& head : *FmDB::getHeadMap())
      if (!head.second->getParent() && head.second->hasRingMembers())
      {
	if (head.second->getRingMemberType() == FmSubAssembly::getClassTypeID())
	  // Skip the Assemblies header, get its children instead
	  this->getChildren(head.second,children);
	else
	  children.push_back(head.second);
      }

    return;
  }

  FmModelMemberBase* mmb = static_cast<FmModelMemberBase*>(parent);
  if (mmb->isOfType(FmRingStart::getClassTypeID())) {

    // Check for sub-headers
    const std::vector<FmRingStart*>& subheaders = ((FmRingStart*)mmb)->getChildren();
    for (FmRingStart* head : subheaders)
      if (head->hasRingMembers())
	children.push_back(head);

    // Check for leafs
    std::vector<FmModelMemberBase*> items;
    ((FmRingStart*)mmb)->getModelMembers(items);
    for (FmModelMemberBase* item : items)
      children.push_back(item);
  }

  else if (mmb->isOfType(FmPart::getClassTypeID())) {

    // parent is a Part, check for element groups
    std::vector<FmElementGroupProxy*> groups;
    ((FmPart*)mmb)->getElementGroups(groups);
    for (FmElementGroupProxy* group : groups)
      children.push_back(group);
  }

  else if (mmb->isOfType(FmSubAssembly::getClassTypeID())) {

    // parent is a Subassembly
    for (const std::pair<const int,FmRingStart*>& head : *((FmSubAssembly*)mmb)->getHeadMap())
      if (!head.second->getParent() && head.second->hasRingMembers())
      {
	if (head.second->getRingMemberType() == FmSubAssembly::getClassTypeID())
	  // Skip the Assemblies header, get its children instead
	  this->getChildren(head.second,children);
	else
	  children.push_back(head.second);
      }
  }

#if LV_DEBUG > 1
  if (children.empty()) return;
  std::cout <<"================================\n";
  reportItem(parent,"Unverified children of: ");
  for (FFaListViewItem* ch : children) reportItem(ch,"\t");
  std::cout <<"================================"<< std::endl;
#endif
}
//----------------------------------------------------------------------------

std::string FapUASimModelListView::getItemText(FFaListViewItem* item)
{
  if (dynamic_cast<FmRingStart*>(item))
    return item->getItemName();

#ifndef LV_DEBUG
  if (dynamic_cast<FmAssemblyBase*>(item) && !dynamic_cast<FmStructAssembly*>(item))
    // Try leave out the user ID for positioned assembly objects
    // (they are normally very few and of different sub-classes
    // which is sufficient for proper identification)
    return item->getItemDescr();
#endif

  FFaNumStr txt("[%d]",item->getItemID());
  if (debugMode)
    txt += FFaNumStr("{%d}",item->getItemBaseID());
  txt += " " + item->getItemDescr();
  return txt;
}
//----------------------------------------------------------------------------

/*!
  Use this method instead of FapEventManager::isObjectOfTypeSelected when
  the class to type check does not have a working getClassTypeID method,
  such as all the child classes of FmSubAssembly, etc.
*/

template<class T> static bool isObjectOfTypeSelected(const T&)
{
  if (dynamic_cast<T*>(FapEventManager::getTmpSelection()))
    return true;
  else if (dynamic_cast<FmModelMemberBase*>(FapEventManager::getTmpSelection()))
    return false;
  else if (dynamic_cast<T*>(FapEventManager::getFirstPermSelectedObject()))
    return true;
  else
    return false;
}

//----------------------------------------------------------------------------

FFuaUICommands* FapUASimModelListView::getCommands()
{
  FuaItemsLVCommands* cmds = new FuaItemsLVCommands();

  // Setting up sub menu command headers :

  this->createHeader.clear();
  this->createHeader.setText("Create");
  this->createSpringFunctionHeader.clear();
  this->createSpringFunctionHeader.setText("Spring characteristics");
  this->createSpringFunctionHeader.setSmallIcon(spring_xpm);
  this->createDamperFunctionHeader.clear();
  this->createDamperFunctionHeader.setText("Damper characteristics");
  this->createDamperFunctionHeader.setSmallIcon(damper_xpm);
  this->createFrictionHeader.clear();
  this->createFrictionHeader.setText("Friction");
  this->createFrictionHeader.setSmallIcon(friction_xpm);

  // Build menus

  cmds->add("cmdId_viewCtrl_zoomTo");
  cmds->add(NULL);

  cmds->addHeader(&this->createHeader);

  this->createHeader.add(&this->createSpringFunctionHeader);
  this->createSpringFunctionHeader.add("cmdId_function_SprTransStiff");
  this->createSpringFunctionHeader.add("cmdId_function_SprTransForce");
  this->createSpringFunctionHeader.add("cmdId_function_SprRotStiff");
  this->createSpringFunctionHeader.add("cmdId_function_SprRotTorque");
  this->createSpringFunctionHeader.add("cmdId_function_SpringCharTrans");
  this->createSpringFunctionHeader.add("cmdId_function_SpringCharRot");

  this->createHeader.add(&this->createDamperFunctionHeader);
  this->createDamperFunctionHeader.add("cmdId_function_DaTransCoeff");
  this->createDamperFunctionHeader.add("cmdId_function_DaTransForce");
  this->createDamperFunctionHeader.add("cmdId_function_DaRotCoeff");
  this->createDamperFunctionHeader.add("cmdId_function_DaRotTorque");

  this->createHeader.addSeparator();
  this->createHeader.add(&this->createFrictionHeader);
  this->createFrictionHeader.add("cmdId_dBCreate_RotFriction");
  this->createFrictionHeader.add("cmdId_dBCreate_TransFriction");
  this->createFrictionHeader.add("cmdId_dBCreate_BearingFriction");
  this->createFrictionHeader.add("cmdId_dBCreate_PrismFriction");
  this->createFrictionHeader.add("cmdId_dBCreate_CamFriction");

  this->createHeader.addSeparator();
  this->createHeader.add("cmdId_function_GeneralFunction");
  this->createHeader.add("cmdId_function_DriveFile");
  if (FapLicenseManager::hasFeature("FA-TII"))
    this->createHeader.add("cmdId_function_RoadFunction");
  if (FapLicenseManager::hasFeature("FA-WND") || FapLicenseManager::hasFeature("FA-RIS")) {
    this->createHeader.add("cmdId_function_WaveFunction");
    this->createHeader.add("cmdId_function_CurrFunction");
  }
#ifdef FT_HAS_EXTCTRL
  this->createHeader.addSeparator();
  this->createHeader.add("cmdId_dBCreate_external_ctrl_sys");
#endif
  this->createHeader.addSeparator();
  this->createHeader.add("cmdId_dBCreate_file_reference");
  this->createHeader.addSeparator();
  this->createHeader.add("cmdId_dBCreate_BeamProperty");
  this->createHeader.add("cmdId_dBCreate_MaterialProperty");
  this->createHeader.addSeparator();
  this->createHeader.add("cmdId_dBCreate_Assembly");

  bool convertable = false, convertableSprDa = false, convertDriveFile = false;
  FapFunctionCmds::getConvertFuncSensitivity(convertable, convertableSprDa, convertDriveFile);

  if (convertable) {
    this->convertHeader.clear();
    this->convertHeader.setText("Convert function");
    cmds->add(NULL);
    cmds->addHeader(&this->convertHeader);

    if (convertableSprDa) {
      this->convertToSpringHeader.clear();
      this->convertToSpringHeader.setText("Spring characteristics");
      this->convertToSpringHeader.setSmallIcon(spring_xpm);
      this->convertHeader.add(&this->convertToSpringHeader);

      this->convertToDamperHeader.clear();
      this->convertToDamperHeader.setText("Damper characteristics");
      this->convertToDamperHeader.setSmallIcon(damper_xpm);
      this->convertHeader.add(&this->convertToDamperHeader);

      this->convertToSpringHeader.add("cmdId_function_ConvertSprTransStiff");
      this->convertToSpringHeader.add("cmdId_function_ConvertSprTransForce");
      this->convertToSpringHeader.add("cmdId_function_ConvertSprRotStiff");
      this->convertToSpringHeader.add("cmdId_function_ConvertSprRotTorque");

      this->convertToDamperHeader.add("cmdId_function_ConvertDaTransCoeff");
      this->convertToDamperHeader.add("cmdId_function_ConvertDaTransForce");
      this->convertToDamperHeader.add("cmdId_function_ConvertDaRotCoeff");
      this->convertToDamperHeader.add("cmdId_function_ConvertDaRotTorque");
    }
    this->convertHeader.add("cmdId_function_ConvertGeneralFunction");
    if (convertDriveFile)
      this->convertHeader.add("cmdId_function_ConvertDriveFile");
    if (FapLicenseManager::hasFeature("FA-TII"))
      this->convertHeader.add("cmdId_function_ConvertRoadFunction");
  }

  if (FapEventManager::isObjectOfTypeSelected(FmSubAssembly::getClassTypeID()))
    cmds->add("cmdId_file_loadLink");

  if (FapEventManager::isObjectOfTypeSelected(FmLink::getClassTypeID()) ||
      FapEventManager::isObjectOfTypeSelected(FmElementGroupProxy::getClassTypeID())) {
    cmds->add(NULL);
    cmds->add("cmdId_LinkSelection_hide");
    cmds->add("cmdId_LinkSelection_show");
  }
  if (FapEventManager::isObjectOfTypeSelected(FmStructPropertyBase::getClassTypeID()) ||
      FapEventManager::isObjectOfTypeSelected(FmEngine::getClassTypeID()))
    cmds->add("cmdId_edit_copyObject");
  if (FapEventManager::isObjectOfTypeSelected(FmSubAssembly::getClassTypeID()))
    cmds->add("cmdId_edit_copySubassembly");
  if (FapEventManager::isObjectOfTypeSelected(FmPart::getClassTypeID())) {
    cmds->add("cmdId_edit_copyLink");
    cmds->add("cmdId_edit_mergeParts");
    cmds->add("cmdId_file_changeLink");
    cmds->add("cmdId_export_exportLink");
  }
  if (FapEventManager::isObjectOfTypeSelected(FmBeam::getClassTypeID()))
    cmds->add("cmdId_edit_splitBeam");
  if (FapEventManager::isObjectOfTypeSelected(FmCamJoint::getClassTypeID()))
    cmds->add("cmdId_edit_orientCam");
  if (FapEventManager::isObjectOfTypeSelected(FmPart::getClassTypeID()) ||
      FapEventManager::isObjectOfTypeSelected(FmElementGroupProxy::getClassTypeID())) {

    cmds->add("cmdId_StrainCoat_selection");

    cmds->add(NULL);

    cmds->addHeader(&this->solveHeader);

    this->solveHeader.clear();
    this->solveHeader.setText("Solve");
    this->solveHeader.add("cmdId_solve_solveLink");
    this->solveHeader.add("cmdId_solve_reduceLink");
    this->solveHeader.add("cmdId_solve_solveStressOnLink");
    this->solveHeader.add("cmdId_solve_solveModesOnLink");
    this->solveHeader.add("cmdId_solve_solveRosetteOnLink");
    this->solveHeader.add("cmdId_solve_solveStrainCoatOnLink");
  }

  if (FapLicenseManager::hasFeature("FA-WND")) {

    if (FapEventManager::isObjectOfTypeSelected(FmBeam::getClassTypeID()) ||
	FapEventManager::isObjectOfTypeSelected(FmTriad::getClassTypeID())) {

      cmds->add(NULL);
      cmds->addHeader(&this->resultHeader);

      this->resultHeader.clear();
      this->resultHeader.setText("Result");
      this->resultHeader.add("cmdId_dBCreate_beamForceGraph");
    }
    if (isObjectOfTypeSelected(FmBladeDesign(true)))
      cmds->add("cmdId_tools_bladeDefinition");

    if (isObjectOfTypeSelected(FmTurbine(false,true)))
      cmds->add("cmdId_tools_createTurbineAssembly");

    if (isObjectOfTypeSelected(FmTower(true)))
      cmds->add("cmdId_tools_createTurbineTower");
  }

  if (FapLicenseManager::hasFeature("FA-RIS"))
    if (isObjectOfTypeSelected(FmRiser(true)) || isObjectOfTypeSelected(FmSoilPile(true)))
      cmds->add("cmdId_tools_createBeamstringPair");

  FmRingStart* seHead = FmDB::getHead(FmSimulationEvent::getClassTypeID());
  if (FapEventManager::isTmpSelected(seHead) || FapEventManager::isPermSelected(seHead)) {
    cmds->add(NULL);
    cmds->add("cmdId_tools_eventDefinition");
  }

  if (FapEventManager::isObjectOfTypeSelected(FmSimulationModelBase::getClassTypeID()) ||
      FapEventManager::isObjectOfTypeSelected(FmSubAssembly::getClassTypeID())) {
    cmds->add(NULL);
    cmds->add("cmdId_tools_objectBrowser");
  }

  cmds->add(NULL);

  cmds->add("cmdId_listView_sortListViewByID");
  cmds->add("cmdId_listView_sortListViewByName");

  if (FapEventManager::isObjectOfTypeSelected(FmSubAssembly::getClassTypeID())) {
    cmds->add(NULL);
    cmds->add("cmdId_SubassemblySelection_show");
    cmds->add("cmdId_SubassemblySelection_hide");
  }

  if (FapEventManager::hasTmpSelection() || FapEventManager::hasPermSelection()) {
    cmds->add(NULL);
    cmds->add("cmdId_edit_erase");
  }

  return cmds;
}
