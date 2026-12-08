// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#include "vpmApp/vpmAppUAMap/FapUAMainWindow.H"
#include "vpmApp/vpmAppCmds/FapFileCmds.H"
#include "vpmApp/vpmAppCmds/FapToolsCmds.H"
#include "vpmApp/FapLicenseManager.H"
#include "vpmUI/vpmUITopLevels/FuiMainWindow.H"
#include "vpmUI/Icons/FuiIconPixmaps.H"
#include "vpmUI/Fui.H"
#include "vpmPM/FpPM.H"
#include "FiUserElmPlugin/FiUserElmPlugin.H"
#include "FFuLib/FFuAuxClasses/FFuaCmdItem.H"
#include "FFaLib/FFaCmdLineArg/FFaCmdLineArg.H"


Fmd_SOURCE_INIT(FAPUAMAINWINDOW, FapUAMainWindow, FapUAExistenceHandler);

//----------------------------------------------------------------------------

FapUAMainWindow::FapUAMainWindow(FuiMainWindow* uic)
 : FapUAExistenceHandler(uic), FapUACommandHandler(uic), FapUAFinishHandler(uic)
{
  Fmd_CONSTRUCTOR_INIT(FapUAMainWindow);

  this->ui = uic;

  this->fileHeader.setText("File");
  this->editHeader.setText("Edit");
  this->viewHeader.setText("View");
  this->toolsHeader.setText("Tools");
  this->windpowerHeader.setText("Windpower");
  this->marineHeader.setText("Marine");
  this->mechHeader.setText("Mechanism");
  this->ctrlHeader.setText("Control");
  this->solveMainHeader.setText("Solve");
  this->resultHeader.setText("Result");
  this->addonsHeader.setText("Addons");
  this->windowsHeader.setText("Windows");
  this->helpHeader.setText("Help");
}
//----------------------------------------------------------------------------

FFuaUICommands* FapUAMainWindow::getCommands()
{
  FuaMainWindowCommands* cmds = new FuaMainWindowCommands();

  //menubar
  cmds->menuBar.clear();

  cmds->menuBar.push_back(&this->fileHeader);
  cmds->menuBar.push_back(&this->editHeader);
  cmds->menuBar.push_back(&this->viewHeader);
  cmds->menuBar.push_back(&this->toolsHeader);
  if (FapLicenseManager::hasFeature("FA-WND"))
    cmds->menuBar.push_back(&this->windpowerHeader);
  if (FapLicenseManager::hasFeature("FA-WND") ||
      FapLicenseManager::hasFeature("FA-RIS"))
    cmds->menuBar.push_back(&this->marineHeader);
  cmds->menuBar.push_back(&this->mechHeader);
  if (FapLicenseManager::hasFeature("FA-CTR"))
    cmds->menuBar.push_back(&this->ctrlHeader);
  cmds->menuBar.push_back(&this->solveMainHeader);
  cmds->menuBar.push_back(&this->resultHeader);

  bool haveAddOns = FapToolsCmds::haveAddons();
  if (haveAddOns)
    cmds->menuBar.push_back(&this->addonsHeader);

  cmds->menuBar.push_back(&this->windowsHeader);
  cmds->menuBar.push_back(&this->helpHeader);

  //file
  this->fileHeader.clear();

  this->fileHeader.add("cmdId_file_nu");
  this->fileHeader.add("cmdId_file_open");

  int i = 0;
  this->fileRecentHeader.clear();
  this->fileRecentHeader.setText("Recent models");
  for (const std::string& model : FpPM::recentModels())
    if (FFuaCmdItem* item = FFuaCmdItem::getCmdItem("cmdId_file_recent" + std::to_string(i++)); item)
    {
      item->setToolTip("Open the model " + model);
      item->setText(std::to_string(i) + " " + model);
      this->fileRecentHeader.add(item);
    }
  this->fileHeader.add(&this->fileRecentHeader);

  this->fileHeader.addSeparator();
  this->fileHeader.add("cmdId_file_save");
  this->fileHeader.add("cmdId_file_saveAs");

  this->fileHeader.addSeparator();
  this->fileHeader.add("cmdId_file_loadLink");
  this->fileHeader.add("cmdId_file_setLinkRepository");
  this->fileHeader.addSeparator();
  this->fileHeader.add("cmdId_file_importBeamCS");
  this->fileHeader.addSeparator();
  this->fileHeader.add("cmdId_file_importAssembly");

  this->fileExportHeader.clear();
  this->fileExportHeader.setText("Export");
  this->fileExportHeader.add("cmdId_export_exportObject");
  this->fileExportHeader.add("cmdId_export_exportView");
  this->fileExportHeader.add("cmdId_export_exportAnimation");
  this->fileExportHeader.add("cmdId_export_exportAllCurves");
  if (FapLicenseManager::hasFeature("FA-SAP")) {
    this->fileExportHeader.addSeparator();
    this->fileExportHeader.add("cmdId_export_exportCGeo");
    this->fileExportHeader.add("cmdId_export_dtsDigitalTwin");
  }
  this->fileHeader.addSeparator();
  this->fileHeader.add(&this->fileExportHeader);

  this->fileHeader.addSeparator();
  this->fileHeader.add("cmdId_file_exit");

  //edit
  this->editHeader.clear();

  this->editHeader.add("cmdId_edit_copyObject");
  this->editHeader.add("cmdId_edit_copySubassembly");
  this->editHeader.add("cmdId_edit_copyLink");
  this->editHeader.add("cmdId_edit_splitBeam");
  this->editHeader.add("cmdId_edit_orientCam");

  this->editHeader.addSeparator();
  this->editHeader.add("cmdId_edit_erase");

  /* doesn't work properly yet
  this->editHeader.addSeparator();
  this->editHeader.add("cmdId_edit_undo");
  */

  this->editHeader.addSeparator();
  this->editHeader.add("cmdId_listView_ensureListViewSelectedVisible");
  this->editHeader.add("cmdId_backward_select");
  this->editHeader.add("cmdId_forward_select");

  this->editHeader.addSeparator();
  this->editHeader.add("cmdId_tools_modelPreferences");

  //view
  this->viewHeader.clear();

  this->viewZoomHeader.clear();
  this->viewZoomHeader.setText("Zoom");
  this->viewZoomHeader.setSmallIcon(zoom_xpm);
  this->viewZoomHeader.add("cmdId_viewCtrl_zoomAll");
  this->viewZoomHeader.add("cmdId_viewCtrl_zoomTo");
  this->viewZoomHeader.add("cmdId_viewCtrl_zoomWindow");
  /* currently not available with Qwt 6.1.2
  this->viewZoomHeader.add("cmdId_viewCtrl_zoomAllWindow");
  */
  this->viewZoomHeader.add("cmdId_viewCtrl_zoomIn");
  this->viewZoomHeader.add("cmdId_viewCtrl_zoomOut");
  this->viewHeader.add(&this->viewZoomHeader);

  this->viewShiftHeader.clear();
  this->viewShiftHeader.setText("Pan");
  this->viewShiftHeader.setSmallIcon(pan_xpm);
  this->viewShiftHeader.add("cmdId_viewCtrl_shiftLeft");
  this->viewShiftHeader.add("cmdId_viewCtrl_shiftRight");
  this->viewShiftHeader.add("cmdId_viewCtrl_shiftUp");
  this->viewShiftHeader.add("cmdId_viewCtrl_shiftDown");
  this->viewHeader.addSeparator();
  this->viewHeader.add(&this->viewShiftHeader);

  this->viewHeader.addSeparator();
  this->viewHeader.add("cmdId_viewCtrl_solidView");
  this->viewHeader.add("cmdId_viewCtrl_solidViewNoEdge");
  this->viewHeader.add("cmdId_viewCtrl_lineView");
  this->viewHeader.add("cmdId_viewCtrl_flatShadedView");
  this->viewHeader.add("cmdId_viewCtrl_topLightOnly");

  this->viewHeader.addSeparator();
  this->viewHeader.add("cmdId_viewCtrl_perspectiveView");
  this->viewHeader.add("cmdId_viewCtrl_parallellView");

  this->viewPredefHeader.clear();
  this->viewPredefHeader.setText("Predefined Views");
  this->viewPredefHeader.add("cmdId_viewCtrl_isometricView");
  this->viewPredefHeader.add("cmdId_viewCtrl_XYpZpY");
  this->viewPredefHeader.add("cmdId_viewCtrl_XYnZpY");
  this->viewPredefHeader.add("cmdId_viewCtrl_XZnYpZ");
  this->viewPredefHeader.add("cmdId_viewCtrl_XZpYpZ");
  this->viewPredefHeader.add("cmdId_viewCtrl_YZpXpZ");
  this->viewPredefHeader.add("cmdId_viewCtrl_YZnXpZ");
  this->viewHeader.addSeparator();
  this->viewHeader.add(&this->viewPredefHeader);

  this->viewHeader.addSeparator();
  this->viewHeader.add("cmdId_mainWin_showModelManager");
  this->viewHeader.add("cmdId_mainWin_showProperties");

  //tools
  this->toolsHeader.clear();

  this->toolsHeader.add("cmdId_tools_viewFilter");
  this->toolsHeader.add("cmdId_mech3DObj_setObjAppearance");

  this->toolsHeader.addSeparator();
  this->toolsHeader.add("cmdId_tools_objectBrowser");

  this->toolsHeader.addSeparator();
  this->toolsHeader.add("cmdId_tools_distance");
  this->toolsHeader.add("cmdId_tools_angle");

  this->toolsHeader.addSeparator();
  if (FapLicenseManager::hasFeature("FA-CTR"))
    this->toolsHeader.add("cmdId_ctrl_gridSnap");
  this->toolsHeader.add("cmdId_tools_linkRamSettings");
#if defined(win32) || defined(win64)
  this->toolsHeader.add("cmdId_tools_setFileAssociations");
#endif
  this->toolsHeader.add("cmdId_tools_plugins");

  //windpower
  this->windpowerHeader.clear();

  this->windpowerHeader.add("cmdId_tools_airfoilDefinition");
  this->windpowerHeader.add("cmdId_tools_bladeDefinition");
  this->windpowerHeader.add("cmdId_tools_createTurbineAssembly");
  this->windpowerHeader.add("cmdId_tools_createTurbineTower");

  this->windpowerHeader.addSeparator();
  this->windpowerHeader.add("cmdId_tools_airEnvironment");

  if (FapLicenseManager::hasFeature("FA-SEV")) {
    this->windpowerHeader.addSeparator();
    this->windpowerHeader.add("cmdId_file_createEvents");
  }

  //addons
  this->addonsHeader.clear();
  if (haveAddOns) {
    std::string addon;
    for (i = 0; FapToolsCmds::getAddonExe(i,addon); i++)
      if (FFuaCmdItem* item = FFuaCmdItem::getCmdItem("cmdId_tools_addon" + std::to_string(i)); item)
      {
        item->setToolTip(addon);
        item->setText(addon + "...");
        this->addonsHeader.add(item);
      }
  }

  //marine
  this->marineHeader.clear();

  this->marineHeader.add("cmdId_function_WaveFunction");
  this->marineHeader.add("cmdId_function_CurrFunction");
  this->marineHeader.add("cmdId_dBCreate_VesselMotion");

  this->marineHeader.addSeparator();
  this->marineHeader.add("cmdId_tools_seaEnvironment");

  this->marineHeader.addSeparator();
  this->marineHeader.add("cmdId_file_createRiser");
  this->marineHeader.add("cmdId_file_createJacket");
  this->marineHeader.add("cmdId_file_createPile");
  if (FapLicenseManager::hasFeature("FA-SEV"))
    this->marineHeader.add("cmdId_file_createEvents");

  if (FapLicenseManager::hasFeature("FA-RIS")) {
    this->marineHeader.add("cmdId_dBCreate_mooring");
    this->marineHeader.addSeparator();
    this->marineHeader.add("cmdId_tools_createBeamstringPair");
  }

  //mech
  this->mechHeader.clear();

  this->createSpiderHeader.clear();
  this->createSpiderHeader.setText("Surface Connector");
  this->createSpiderHeader.setSmallIcon(spider_xpm);
  this->createSpiderHeader.setToolTip("Create a surface connector to connect a Triad to an FE mesh");

  this->createRigidSpiderHeader.clear();
  this->createRigidSpiderHeader.setText("Rigid surface");
  this->createRigidSpiderHeader.setSmallIcon(spider_gen_xpm);

  this->createFlexibleSpiderHeader.clear();
  this->createFlexibleSpiderHeader.setText("Flexible surface");
  this->createFlexibleSpiderHeader.setSmallIcon(spider_geom_xpm);

  this->createJointHeader.clear();
  this->createJointHeader.setText("Joints");
  this->createJointHeader.setSmallIcon(revJoint_xpm);

  this->createFrictionHeader.clear();
  this->createFrictionHeader.setText("Friction");
  this->createFrictionHeader.setSmallIcon(friction_xpm);

  this->createSensorHeader.clear();
  this->createSensorHeader.setText("Sensor");
  this->createSensorHeader.setSmallIcon(makeSimpleSensor_xpm);

  this->createSpringFunctionHeader.clear();
  this->createSpringFunctionHeader.setText("Spring characteristics");
  this->createSpringFunctionHeader.setSmallIcon(spring_xpm);

  this->createDamperFunctionHeader.clear();
  this->createDamperFunctionHeader.setText("Damper characteristics");
  this->createDamperFunctionHeader.setSmallIcon(damper_xpm);

  this->createWellHeader.clear();
  this->createWellHeader.setText("Oil Well");

  this->createUDEHeader.clear();
  this->createUDEHeader.setText("User-defined Elements");

  this->mechHeader.add("cmdId_mech3DObj_attach");
  this->mechHeader.add("cmdId_mech3DObj_detach");
  this->mechHeader.add("cmdId_mech3DObj_pointToPointMove");
  this->mechHeader.add("cmdId_mech3DObj_allignCS");
  this->mechHeader.add("cmdId_mech3DObj_allignRotations");
  this->mechHeader.add("cmdId_moveToCenter");
  this->mechHeader.add("cmdId_mech3DObj_createSticker");
  this->mechHeader.add("cmdId_edit_eraseStickers");

  this->mechHeader.addSeparator();
  this->mechHeader.add("cmdId_file_loadLink");
  this->mechHeader.add("cmdId_dBCreate_generic_part");
  this->mechHeader.add("cmdId_dBCreate_beams");

  this->mechHeader.addSeparator();
  this->mechHeader.add("cmdId_mech3DObj_createTriad");

  this->mechHeader.addSeparator();
  this->mechHeader.add(&this->createSpiderHeader);
  this->createSpiderHeader.add(&this->createFlexibleSpiderHeader);
  this->createFlexibleSpiderHeader.add("cmdId_createRBE3GeomSpider");
  this->createFlexibleSpiderHeader.add("cmdId_createRBE3GeneralSpider");
  this->createSpiderHeader.add(&this->createRigidSpiderHeader);
  this->createRigidSpiderHeader.add("cmdId_createRBE2GeomSpider");
  this->createRigidSpiderHeader.add("cmdId_createRBE2GeneralSpider");

  this->mechHeader.addSeparator();
  this->mechHeader.add(&this->createJointHeader);
  this->createJointHeader.add("cmdId_mech3DObj_createRevJoint");
  this->createJointHeader.add("cmdId_mech3DObj_createBallJoint");
  this->createJointHeader.add("cmdId_mech3DObj_createRigidJoint");
  this->createJointHeader.add("cmdId_mech3DObj_createFreeJoint");
  this->createJointHeader.add("cmdId_mech3DObj_createFreeJoint2");

  this->createJointHeader.addSeparator();
  this->createJointHeader.add("cmdId_mech3DObj_createPrismJoint");
  this->createJointHeader.add("cmdId_mech3DObj_createPrismJoint2");
  this->createJointHeader.add("cmdId_mech3DObj_createCylJoint");
  this->createJointHeader.add("cmdId_mech3DObj_createCylJoint2");
  this->createJointHeader.add("cmdId_mech3DObj_createCamJoint");

  this->mechHeader.addSeparator();
  this->mechHeader.add("cmdId_mech3DObj_createGear");
  this->mechHeader.add("cmdId_mech3DObj_createRackPinon");

  this->mechHeader.addSeparator();
  this->mechHeader.add("cmdId_mech3DObj_createSpring");
  this->mechHeader.add("cmdId_mech3DObj_createDamper");

  this->mechHeader.add(&this->createSpringFunctionHeader);
  this->createSpringFunctionHeader.add("cmdId_function_SprTransStiff");
  this->createSpringFunctionHeader.add("cmdId_function_SprTransForce");
  this->createSpringFunctionHeader.add("cmdId_function_SprRotStiff");
  this->createSpringFunctionHeader.add("cmdId_function_SprRotTorque");
  this->createSpringFunctionHeader.add("cmdId_function_SpringCharTrans");
  this->createSpringFunctionHeader.add("cmdId_function_SpringCharRot");

  this->createDamperFunctionHeader.clear();
  this->mechHeader.add(&this->createDamperFunctionHeader);
  this->createDamperFunctionHeader.add("cmdId_function_DaTransCoeff");
  this->createDamperFunctionHeader.add("cmdId_function_DaTransForce");
  this->createDamperFunctionHeader.add("cmdId_function_DaRotCoeff");
  this->createDamperFunctionHeader.add("cmdId_function_DaRotTorque");

  this->mechHeader.addSeparator();
  this->mechHeader.add(&this->createFrictionHeader);
  this->createFrictionHeader.add("cmdId_dBCreate_RotFriction");
  this->createFrictionHeader.add("cmdId_dBCreate_TransFriction");
  this->createFrictionHeader.add("cmdId_dBCreate_BearingFriction");
  this->createFrictionHeader.add("cmdId_dBCreate_PrismFriction");
  this->createFrictionHeader.add("cmdId_dBCreate_CamFriction");

  if (FapLicenseManager::hasFeature("FA-TII")) {
    this->mechHeader.addSeparator();
    this->mechHeader.add("cmdId_mech3DObj_createTire");
    this->mechHeader.add("cmdId_mech3DObj_createRoad");
    this->mechHeader.add("cmdId_function_RoadFunction");
  }

  this->mechHeader.addSeparator();
  this->mechHeader.add("cmdId_mech3DObj_createForce");
  this->mechHeader.add("cmdId_mech3DObj_createTorque");

  this->mechHeader.addSeparator();
  this->mechHeader.add(&this->createSensorHeader);
  this->createSensorHeader.add("cmdId_mech3DObj_createSimpleSensor");
  this->createSensorHeader.add("cmdId_mech3DObj_createRelativeSensor");
  this->createSensorHeader.add("cmdId_mech3DObj_createAngleSensor");
  this->mechHeader.add("cmdId_createStrainRosette");

  this->mechHeader.addSeparator();
  this->mechHeader.add("cmdId_function_GeneralFunction");
  this->mechHeader.add("cmdId_function_DriveFile");

#ifdef FT_HAS_EXTCTRL
  this->mechHeader.addSeparator();
  this->mechHeader.add("cmdId_dBCreate_external_ctrl_sys");
#endif

  this->mechHeader.addSeparator();
  this->mechHeader.add("cmdId_dBCreate_file_reference");

  this->mechHeader.addSeparator();
  this->mechHeader.add("cmdId_dBCreate_GenericDBObject");

  this->mechHeader.addSeparator();
  this->mechHeader.add("cmdId_dBCreate_MaterialProperty");
  this->mechHeader.add("cmdId_dBCreate_BeamProperty");

  int eTypes[10];
  int nTypes = FiUserElmPlugin::instance()->getElementTypes(10,eTypes);
  if (nTypes > 0) {
    this->mechHeader.addSeparator();
    this->mechHeader.add(&this->createUDEHeader);
    char typeName[64];
    for (i = 0; i < nTypes; i++)
      if (FFuaCmdItem* item = FFuaCmdItem::getCmdItem("cmdId_dBCreate_UE" + std::to_string(i)); item)
        if (FiUserElmPlugin::instance()->getTypeName(eTypes[i],64,typeName) > 0)
        {
          item->setText(typeName);
          item->setToolTip(typeName);
          this->createUDEHeader.add(item);
        }
  }

  if (FapLicenseManager::hasFeature("FA-OWL")) {
    this->mechHeader.addSeparator();
    this->mechHeader.add(&this->createWellHeader);
    this->createWellHeader.add("cmdId_file_createPipeSurface");
    this->createWellHeader.add("cmdId_file_createPipeString");
    this->createWellHeader.add("cmdId_file_createDrillString");
  }

  this->mechHeader.addSeparator();
  this->mechHeader.add("cmdId_dBCreate_Assembly");

  if (FapLicenseManager::hasFeature("FA-SEV")) {
    this->mechHeader.addSeparator();
    this->mechHeader.add("cmdId_file_createEvents");
    this->mechHeader.add("cmdId_tools_eventDefinition");
  }

  //ctrl
  this->ctrlHeader.clear();

  this->ctrlHeader.add("cmdId_ctrl3DObj_rotate");
  this->ctrlHeader.add("cmdId_ctrl3DObj_addPoint");
  this->ctrlHeader.add("cmdId_ctrl3DObj_removePoint");

  this->ctrlHeader.addSeparator();
  this->ctrlHeader.add("cmdId_ctrl3DObj_createInput");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createOutput");

  this->ctrlHeader.addSeparator();
  this->ctrlHeader.add("cmdId_ctrl3DObj_createAmplifier");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createPower");

  this->ctrlHeader.addSeparator();
  this->ctrlHeader.add("cmdId_ctrl3DObj_createComparator");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createAdder");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createMultiplyer");

  this->ctrlHeader.addSeparator();
  this->ctrlHeader.add("cmdId_ctrl3DObj_createIntegrator");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createLimDerivator");

  this->ctrlHeader.addSeparator();
  this->ctrlHeader.add("cmdId_ctrl3DObj_createTimeDelay");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createSampleHold");

  this->ctrlHeader.addSeparator();
  this->ctrlHeader.add("cmdId_ctrl3DObj_createLogicalSwitch");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createLimitation");

  this->ctrlHeader.addSeparator();
  this->ctrlHeader.add("cmdId_ctrl3DObj_createDeadZone");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createHysteresis");

  this->ctrlHeader.addSeparator();
  this->ctrlHeader.add("cmdId_ctrl3DObj_createPid");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createPi");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createPd");

  this->ctrlHeader.addSeparator();
  this->ctrlHeader.add("cmdId_ctrl3DObj_createPlimIlimD");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createPIlimD");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createPlimI");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createPlimD");

  this->ctrlHeader.addSeparator();
  this->ctrlHeader.add("cmdId_ctrl3DObj_createRealPole");
  this->ctrlHeader.add("cmdId_ctrl3DObj_createCompConjPole");

  this->ctrlHeader.addSeparator();
  this->ctrlHeader.add("cmdId_ctrl3DObj_create1ordTF");
  this->ctrlHeader.add("cmdId_ctrl3DObj_create2ordTF");

  //solve
  this->solveMainHeader.clear();

#ifdef FT_HAS_SOLVERS
  this->solveMainHeader.add("cmdId_solve_reduceAllLinks");
#endif
  this->solveMainHeader.add("cmdId_solve_solveDynamicsBasic");
  this->solveMainHeader.add("cmdId_solve_solveDynamicsAdvanced");
#ifdef FT_HAS_SOLVERS
  this->solveMainHeader.add("cmdId_solve_solveStress");
  this->solveMainHeader.add("cmdId_solve_solveModes");
  this->solveMainHeader.add("cmdId_solve_solveRosette");
  if (FapLicenseManager::hasFeature("FA-DRB"))
    this->solveMainHeader.add("cmdId_solve_solveStrainCoat");
  this->solveMainHeader.add("cmdId_solve_solveAll");
  if (FapLicenseManager::hasFeature("FA-SEV"))
    this->solveMainHeader.add("cmdId_solve_solveEvents");
  this->solveMainHeader.add("cmdId_solve_prepareBatch");

  this->solveMainHeader.addSeparator();
  this->solveMainHeader.add("cmdId_solve_manageSolveStress");
  this->solveMainHeader.add("cmdId_solve_manageSolveModes");
  this->solveMainHeader.add("cmdId_solve_manageSolveRosette");
  if (FapLicenseManager::hasFeature("FA-DRB"))
    this->solveMainHeader.add("cmdId_solve_manageSolveStrainCoat");
  this->solveMainHeader.add("cmdId_tools_preferences");

  this->solveMainHeader.addSeparator();
  this->solveMainHeader.add("cmdId_solve_stopSolver");
#endif

  //result
  this->resultHeader.clear();

  this->resultHeader.add("cmdId_graph_showRDBSelector");
  this->resultHeader.add("cmdId_dBCreate_graph");
  this->resultHeader.add("cmdId_dBCreate_curve");
  this->resultHeader.add("cmdId_dBCreate_animation");
  this->resultHeader.add("cmdId_dBCreate_graphGroup");

  this->resultHeader.addSeparator();
  this->resultHeader.add("cmdId_graph_show");
  this->resultHeader.add("cmdId_animation_show");
  this->resultHeader.add("cmdId_animation_hide");
  this->resultHeader.add("cmdId_animation_showControls");

  this->resultHeader.addSeparator();
  this->resultHeader.add("cmdId_tools_miniFileBrowser");
  this->resultHeader.add("cmdId_solve_refreshRDB");
  this->resultHeader.add("cmdId_solve_eraseSimuleRes");
  if (FapLicenseManager::hasFeature("FA-SEV"))
    this->resultHeader.add("cmdId_solve_eraseEventRes");

#ifdef FT_HAS_SOLVERS
  this->resultHeader.addSeparator();
  this->resultHeader.add("cmdId_solve_deleteStressResults");
  this->resultHeader.add("cmdId_solve_deleteModesResults");
  this->resultHeader.add("cmdId_solve_deleteRosetteResults");
  if (FapLicenseManager::hasFeature("FA-DRB"))
    this->resultHeader.add("cmdId_solve_deleteStrainCoatResults");
#endif
  this->resultHeader.addSeparator();
  this->resultHeader.add("cmdId_addResultsProbe");

  //windows
  this->windowsHeader.clear();

  this->windowsHeader.add("cmdId_workSpace_cascade");
  this->windowsHeader.add("cmdId_workSpace_tile");

  this->windowsHeader.addSeparator();
  this->windowsHeader.add("cmdId_workSpace_tabs");
  this->windowsHeader.add("cmdId_workSpace_subWins");

  this->windowsHeader.addSeparator();
  this->windowsHeader.add("cmdId_mech_show");
  if (FapLicenseManager::hasFeature("FA-CTR"))
    this->windowsHeader.add("cmdId_ctrl_show");
  this->windowsHeader.add("cmdId_tools_outputList");

  //help
  this->helpHeader.clear();

  this->helpHeader.add("cmdId_help_startGuide");

  this->helpHeader.addSeparator();
  if (FapLicenseManager::hasUserGuide())
    this->helpHeader.add("cmdId_help_usersGuide");
  if (FapLicenseManager::hasTheoryGuide())
    this->helpHeader.add("cmdId_help_theoryGuide");
  if (FapLicenseManager::hasReferenceGuide())
    this->helpHeader.add("cmdId_contextHelp_select");
  if (FapLicenseManager::hasComAPIGuide())
    this->helpHeader.add("cmdId_help_comApi");
  this->helpHeader.addSeparator();
  this->helpHeader.add("cmdId_help_about");


  //Toolbar order in FuiQtMainWindow constr

  //STD TOOLBAR
  cmds->toolBars[FuiMainWindow::STD].clear();

  cmds->toolBars[FuiMainWindow::STD].push_back(FFuaCmdItem::getCmdItem("cmdId_file_nu"));
  cmds->toolBars[FuiMainWindow::STD].push_back(FFuaCmdItem::getCmdItem("cmdId_file_open"));
  cmds->toolBars[FuiMainWindow::STD].push_back(FFuaCmdItem::getCmdItem("cmdId_file_save"));
  /* doesn't work property yet
  cmds->toolBars[FuiMainWindow::STD].push_back(NULL);
  cmds->toolBars[FuiMainWindow::STD].push_back(FFuaCmdItem::getCmdItem("cmdId_edit_undo"));
  */

  cmds->toolBars[FuiMainWindow::STD].push_back(NULL);
  cmds->toolBars[FuiMainWindow::STD].push_back(FFuaCmdItem::getCmdItem("cmdId_listView_ensureListViewSelectedVisible"));
  cmds->toolBars[FuiMainWindow::STD].push_back(FFuaCmdItem::getCmdItem("cmdId_backward_select"));
  cmds->toolBars[FuiMainWindow::STD].push_back(FFuaCmdItem::getCmdItem("cmdId_forward_select"));
  cmds->toolBars[FuiMainWindow::STD].push_back(FFuaCmdItem::getCmdItem("cmdId_edit_erase"));

  cmds->toolBars[FuiMainWindow::STD].push_back(NULL);
  cmds->toolBars[FuiMainWindow::STD].push_back(FFuaCmdItem::getCmdItem("cmdId_tools_viewFilter"));
  cmds->toolBars[FuiMainWindow::STD].push_back(FFuaCmdItem::getCmdItem("cmdId_mech3DObj_setObjAppearance"));
  cmds->toolBars[FuiMainWindow::STD].push_back(FFuaCmdItem::getCmdItem("cmdId_animation_showControls"));

  //WINDOWS TOOLBAR
  cmds->toolBars[FuiMainWindow::WINDOWS].clear();

  cmds->toolBars[FuiMainWindow::WINDOWS].push_back(FFuaCmdItem::getCmdItem("cmdId_mech_show"));
  if (FapLicenseManager::hasFeature("FA-CTR"))
    cmds->toolBars[FuiMainWindow::WINDOWS].push_back(FFuaCmdItem::getCmdItem("cmdId_ctrl_show"));
  cmds->toolBars[FuiMainWindow::WINDOWS].push_back(FFuaCmdItem::getCmdItem("cmdId_tools_outputList"));
  cmds->toolBars[FuiMainWindow::WINDOWS].push_back(FFuaCmdItem::getCmdItem("cmdId_tools_miniFileBrowser"));
  cmds->toolBars[FuiMainWindow::WINDOWS].push_back(FFuaCmdItem::getCmdItem("cmdId_mainWin_showModelManager"));
  cmds->toolBars[FuiMainWindow::WINDOWS].push_back(FFuaCmdItem::getCmdItem("cmdId_mainWin_showProperties"));

  //SOLVE TOOLBAR
  cmds->toolBars[FuiMainWindow::SOLVE].clear();

#ifdef FT_HAS_SOLVERS
  cmds->toolBars[FuiMainWindow::SOLVE].push_back(FFuaCmdItem::getCmdItem("cmdId_solve_solveDynamicsBasic"));

  this->stressHeader.clear();
  this->stressHeader.setText("Stress Recovery");
  this->stressHeader.add("cmdId_solve_solveStress");
  this->stressHeader.add("cmdId_solve_manageSolveStress");
  cmds->toolBars[FuiMainWindow::SOLVE].push_back(&this->stressHeader);

  this->modesHeader.clear();
  this->modesHeader.setText("Mode Shape Recovery");
  this->modesHeader.add("cmdId_solve_solveModes");
  this->modesHeader.add("cmdId_solve_manageSolveModes");
  cmds->toolBars[FuiMainWindow::SOLVE].push_back(&this->modesHeader);

  this->rosetteHeader.clear();
  this->rosetteHeader.setText("Strain Rosette Recovery");
  this->rosetteHeader.add("cmdId_solve_solveRosette");
  this->rosetteHeader.add("cmdId_solve_manageSolveRosette");
  cmds->toolBars[FuiMainWindow::SOLVE].push_back(&this->rosetteHeader);

  if (FapLicenseManager::hasFeature("FA-DRB")) {
    this->strainCoatHeader.clear();
    this->strainCoatHeader.setText("Strain Coat Recovery");
    this->strainCoatHeader.add("cmdId_solve_solveStrainCoat");
    this->strainCoatHeader.add("cmdId_solve_manageSolveStrainCoat");
    cmds->toolBars[FuiMainWindow::SOLVE].push_back(&this->strainCoatHeader);
  }

  cmds->toolBars[FuiMainWindow::SOLVE].push_back(FFuaCmdItem::getCmdItem("cmdId_solve_solveAll"));
  if (FapLicenseManager::hasFeature("FA-SEV"))
    cmds->toolBars[FuiMainWindow::SOLVE].push_back(FFuaCmdItem::getCmdItem("cmdId_solve_solveEvents"));

  cmds->toolBars[FuiMainWindow::SOLVE].push_back(NULL);
  cmds->toolBars[FuiMainWindow::SOLVE].push_back(FFuaCmdItem::getCmdItem("cmdId_solve_stopSolver"));
  cmds->toolBars[FuiMainWindow::SOLVE].push_back(FFuaCmdItem::getCmdItem("cmdId_solve_eraseSimuleRes"));
  if (FapLicenseManager::hasFeature("FA-SEV"))
    cmds->toolBars[FuiMainWindow::SOLVE].push_back(FFuaCmdItem::getCmdItem("cmdId_solve_eraseEventRes"));
  cmds->toolBars[FuiMainWindow::SOLVE].push_back(FFuaCmdItem::getCmdItem("cmdId_solve_refreshRDB"));
#else
  Fui::getMainWindow()->removeToolBar(FuiMainWindow::SOLVE);
#endif

  //VIEWCTRL TOOLBAR
  cmds->toolBars[FuiMainWindow::VIEWCTRL].clear();

  cmds->toolBars[FuiMainWindow::VIEWCTRL].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_zoomAll"));
  cmds->toolBars[FuiMainWindow::VIEWCTRL].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_zoomTo"));
  cmds->toolBars[FuiMainWindow::VIEWCTRL].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_zoomWindow"));
  /* currently not available with Qwt 6.1.2
  cmds->toolBars[FuiMainWindow::VIEWCTRL].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_zoomAllWindow"));
  */
  cmds->toolBars[FuiMainWindow::VIEWCTRL].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_zoomIn"));
  cmds->toolBars[FuiMainWindow::VIEWCTRL].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_zoomOut"));

  cmds->toolBars[FuiMainWindow::VIEWCTRL].push_back(NULL);
  cmds->toolBars[FuiMainWindow::VIEWCTRL].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_shiftLeft"));
  cmds->toolBars[FuiMainWindow::VIEWCTRL].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_shiftRight"));
  cmds->toolBars[FuiMainWindow::VIEWCTRL].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_shiftUp"));
  cmds->toolBars[FuiMainWindow::VIEWCTRL].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_shiftDown"));

  // Make two extra toolbars, for when only the modeler view or graph views, respectively, are open
  cmds->toolBars[FuiMainWindow::VIEWCTRL1] = { cmds->toolBars[FuiMainWindow::VIEWCTRL][0],
                                               cmds->toolBars[FuiMainWindow::VIEWCTRL][1] };
  cmds->toolBars[FuiMainWindow::VIEWCTRL2] = cmds->toolBars[FuiMainWindow::VIEWCTRL];
  cmds->toolBars[FuiMainWindow::VIEWCTRL2].erase(cmds->toolBars[FuiMainWindow::VIEWCTRL2].begin()+1);

  //3DVIEWS TOOLBAR
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].clear();

  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_solidView"));
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_solidViewNoEdge"));
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_lineView"));
  /* removed to save toolbar space (not-so-important features)
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_flatShadedView"));
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_topLightOnly"));
  */
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_perspectiveView"));
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_parallellView"));

  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(NULL);
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_LinkSelection_show"));
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_LinkSelection_hide"));

  this->threedSymbolSizeHeader.clear();
  this->threedSymbolSizeHeader.setText("Symbol Size");
  this->threedSymbolSizeHeader.setSmallIcon(symbolSize_xpm);
  this->threedSymbolSizeHeader.setToolTip("Set symbol Size");
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(NULL);
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(&this->threedSymbolSizeHeader);
  this->threedSymbolSizeHeader.add("cmdId_viewCtrl_symbolSize0001");
  this->threedSymbolSizeHeader.add("cmdId_viewCtrl_symbolSize001");
  this->threedSymbolSizeHeader.add("cmdId_viewCtrl_symbolSize01");
  this->threedSymbolSizeHeader.add("cmdId_viewCtrl_symbolSize1");
  this->threedSymbolSizeHeader.add("cmdId_viewCtrl_symbolSize10");

  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(NULL);
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_isometricView"));
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_XYpZpY"));
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_XYnZpY"));
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_XZnYpZ"));
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_XZpYpZ"));
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_YZpXpZ"));
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_viewCtrl_YZnXpZ"));

  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(NULL);
  cmds->toolBars[FuiMainWindow::THREEDVIEWS].push_back(FFuaCmdItem::getCmdItem("cmdId_addResultsProbe"));

  //MECH WIND TOOLBAR
  if (FapLicenseManager::hasFeature("FA-WND"))
    cmds->toolBars[FuiMainWindow::MECHWIND] = {
      FFuaCmdItem::getCmdItem("cmdId_tools_airfoilDefinition"),
      FFuaCmdItem::getCmdItem("cmdId_tools_bladeDefinition"),
      FFuaCmdItem::getCmdItem("cmdId_tools_createTurbineAssembly"),
      FFuaCmdItem::getCmdItem("cmdId_tools_createTurbineTower"),
      NULL,
      FFuaCmdItem::getCmdItem("cmdId_tools_airEnvironment"),
      FFuaCmdItem::getCmdItem("cmdId_tools_seaEnvironment")
    };
  else {
    cmds->toolBars[FuiMainWindow::MECHWIND].clear();
    Fui::getMainWindow()->removeToolBar(FuiMainWindow::MECHWIND);
  }

  //MECH CREATE TOOLBAR
  cmds->toolBars[FuiMainWindow::MECHCREATE].clear();

  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(FFuaCmdItem::getCmdItem("cmdId_file_loadLink"));
  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(FFuaCmdItem::getCmdItem("cmdId_dBCreate_generic_part"));
  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(FFuaCmdItem::getCmdItem("cmdId_dBCreate_beams"));

  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(NULL);
  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(FFuaCmdItem::getCmdItem("cmdId_dBCreate_BeamProperty"));
  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(FFuaCmdItem::getCmdItem("cmdId_dBCreate_MaterialProperty"));

  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(NULL);

  this->mechCreateSingleJointHeader.clear();
  this->mechCreateSingleJointHeader.setText("Point-to-point Joints");
  this->mechCreateSingleJointHeader.setMenuButtonPopupMode(true);
  this->mechCreateSingleJointHeader.add("cmdId_mech3DObj_createRevJoint");
  this->mechCreateSingleJointHeader.add("cmdId_mech3DObj_createBallJoint");
  this->mechCreateSingleJointHeader.add("cmdId_mech3DObj_createRigidJoint");
  this->mechCreateSingleJointHeader.add("cmdId_mech3DObj_createFreeJoint");
  this->mechCreateSingleJointHeader.add("cmdId_mech3DObj_createFreeJoint2");
  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(&this->mechCreateSingleJointHeader);

  this->mechCreateMultiJointHeader.clear();
  this->mechCreateMultiJointHeader.setText("Point-to-path Joints");
  this->mechCreateMultiJointHeader.setMenuButtonPopupMode(true);
  this->mechCreateMultiJointHeader.add("cmdId_mech3DObj_createPrismJoint");
  this->mechCreateMultiJointHeader.add("cmdId_mech3DObj_createPrismJoint2");
  this->mechCreateMultiJointHeader.add("cmdId_mech3DObj_createCylJoint");
  this->mechCreateMultiJointHeader.add("cmdId_mech3DObj_createCylJoint2");
  this->mechCreateMultiJointHeader.add("cmdId_mech3DObj_createCamJoint");
  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(&this->mechCreateMultiJointHeader);

  this->mechCreateGearHeader.clear();
  this->mechCreateGearHeader.setText("Gears");
  this->mechCreateGearHeader.setMenuButtonPopupMode(true);
  this->mechCreateGearHeader.add("cmdId_mech3DObj_createGear");
  this->mechCreateGearHeader.add("cmdId_mech3DObj_createRackPinon");
  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(&this->mechCreateGearHeader);

  this->mechCreateSpringHeader.clear();
  this->mechCreateSpringHeader.setText("Axial Springs and Dampers");
  this->mechCreateSpringHeader.setMenuButtonPopupMode(true);
  this->mechCreateSpringHeader.add("cmdId_mech3DObj_createSpring");
  this->mechCreateSpringHeader.add("cmdId_mech3DObj_createDamper");
  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(&this->mechCreateSpringHeader);

  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(FFuaCmdItem::getCmdItem("cmdId_mech3DObj_createTriad"));

  this->mechCreateForceHeader.clear();
  this->mechCreateForceHeader.setText("External Forces");
  this->mechCreateForceHeader.setMenuButtonPopupMode(true);
  this->mechCreateForceHeader.add("cmdId_mech3DObj_createForce");
  this->mechCreateForceHeader.add("cmdId_mech3DObj_createTorque");
  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(&this->mechCreateForceHeader);

  if (FapLicenseManager::hasFeature("FA-TII")) {
    this->mechCreateTireHeader.clear();
    this->mechCreateTireHeader.setText("Tires and Roads");
    this->mechCreateTireHeader.setMenuButtonPopupMode(true);
    this->mechCreateTireHeader.add("cmdId_mech3DObj_createTire");
    this->mechCreateTireHeader.add("cmdId_mech3DObj_createRoad");
    cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(&this->mechCreateTireHeader);
  }

  this->mechCreateSensorHeader.clear();
  this->mechCreateSensorHeader.setText("Sensors");
  this->mechCreateSensorHeader.setMenuButtonPopupMode(true);
  this->mechCreateSensorHeader.add("cmdId_mech3DObj_createSimpleSensor");
  this->mechCreateSensorHeader.add("cmdId_mech3DObj_createRelativeSensor");
  this->mechCreateSensorHeader.add("cmdId_mech3DObj_createAngleSensor");
  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(&this->mechCreateSensorHeader);

  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(FFuaCmdItem::getCmdItem("cmdId_createStrainRosette"));

  cmds->toolBars[FuiMainWindow::MECHCREATE].push_back(&this->createSpiderHeader);

  //MECH MODELLING TOOLBAR
  cmds->toolBars[FuiMainWindow::MECHMODELLINGTOOLS].clear();

  cmds->toolBars[FuiMainWindow::MECHMODELLINGTOOLS].push_back(FFuaCmdItem::getCmdItem("cmdId_mech3DObj_attach"));
  cmds->toolBars[FuiMainWindow::MECHMODELLINGTOOLS].push_back(FFuaCmdItem::getCmdItem("cmdId_mech3DObj_detach"));

  this->mechMoveHeader.clear();
  this->mechMoveHeader.setText("Move Object");
  this->mechMoveHeader.add("cmdId_mech3DObj_pointToPointMove");
  this->mechMoveHeader.add("cmdId_mech3DObj_allignCS");
  this->mechMoveHeader.add("cmdId_mech3DObj_allignRotations");
  this->mechMoveHeader.add("cmdId_moveToCenter");
  cmds->toolBars[FuiMainWindow::MECHMODELLINGTOOLS].push_back(&this->mechMoveHeader);

  /* removed to save toolbar space (stickers not that important)
  this->mechStickerHeader.clear();
  this->mechStickerHeader.setText("Stickers");
  this->mechStickerHeader.add("cmdId_edit_eraseStickers");
  this->mechStickerHeader.add("cmdId_mech3DObj_createSticker");
  cmds->toolBars[FuiMainWindow::MECHMODELLINGTOOLS].push_back(&this->mechStickerHeader);
  */

  //CTRL CREATE TOOLBAR
  if (FapLicenseManager::hasFeature("FA-CTR")) {
    this->ctrlCreateInputHeader.clear();
    this->ctrlCreateInputHeader.setText("Inputs/Outputs");
    this->ctrlCreateInputHeader.add("cmdId_ctrl3DObj_createInput");
    this->ctrlCreateInputHeader.add("cmdId_ctrl3DObj_createOutput");

    this->ctrlCreateAmplifierHeader.clear();
    this->ctrlCreateAmplifierHeader.setText("Amplifiers");
    this->ctrlCreateAmplifierHeader.add("cmdId_ctrl3DObj_createAmplifier");
    this->ctrlCreateAmplifierHeader.add("cmdId_ctrl3DObj_createPower");

    this->ctrlCreateComparatorHeader.clear();
    this->ctrlCreateComparatorHeader.setText("Operators");
    this->ctrlCreateComparatorHeader.add("cmdId_ctrl3DObj_createComparator");
    this->ctrlCreateComparatorHeader.add("cmdId_ctrl3DObj_createAdder");
    this->ctrlCreateComparatorHeader.add("cmdId_ctrl3DObj_createMultiplyer");

    this->ctrlCreateIntegratorHeader.clear();
    this->ctrlCreateIntegratorHeader.setText("Derivators");
    this->ctrlCreateIntegratorHeader.add("cmdId_ctrl3DObj_createIntegrator");
    this->ctrlCreateIntegratorHeader.add("cmdId_ctrl3DObj_createLimDerivator");

    this->ctrlCreateTimeDelayHeader.clear();
    this->ctrlCreateTimeDelayHeader.setText("Delays");
    this->ctrlCreateTimeDelayHeader.add("cmdId_ctrl3DObj_createTimeDelay");
    this->ctrlCreateTimeDelayHeader.add("cmdId_ctrl3DObj_createSampleHold");

    this->ctrlCreateLogicalSwitchHeader.clear();
    this->ctrlCreateLogicalSwitchHeader.setText("Switches");
    this->ctrlCreateLogicalSwitchHeader.add("cmdId_ctrl3DObj_createLogicalSwitch");
    this->ctrlCreateLogicalSwitchHeader.add("cmdId_ctrl3DObj_createLimitation");

    this->ctrlCreateDeadZoneHeader.clear();
    this->ctrlCreateDeadZoneHeader.setText("Hysteresis");
    this->ctrlCreateDeadZoneHeader.add("cmdId_ctrl3DObj_createDeadZone");
    this->ctrlCreateDeadZoneHeader.add("cmdId_ctrl3DObj_createHysteresis");

    this->ctrlCreatePidHeader.clear();
    this->ctrlCreatePidHeader.setText("PIDs");
    this->ctrlCreatePidHeader.add("cmdId_ctrl3DObj_createPid");
    this->ctrlCreatePidHeader.add("cmdId_ctrl3DObj_createPi");
    this->ctrlCreatePidHeader.add("cmdId_ctrl3DObj_createPd");

    this->ctrlCreatePlimIlimDHeader.clear();
    this->ctrlCreatePlimIlimDHeader.setText("Limited PIDs");
    this->ctrlCreatePlimIlimDHeader.add("cmdId_ctrl3DObj_createPlimIlimD");
    this->ctrlCreatePlimIlimDHeader.add("cmdId_ctrl3DObj_createPIlimD");
    this->ctrlCreatePlimIlimDHeader.add("cmdId_ctrl3DObj_createPlimI");
    this->ctrlCreatePlimIlimDHeader.add("cmdId_ctrl3DObj_createPlimD");

    this->ctrlCreateRealPoleHeader.clear();
    this->ctrlCreateRealPoleHeader.setText("Poles");
    this->ctrlCreateRealPoleHeader.add("cmdId_ctrl3DObj_createRealPole");
    this->ctrlCreateRealPoleHeader.add("cmdId_ctrl3DObj_createCompConjPole");

    this->ctrlCreate1ordTFHeader.clear();
    this->ctrlCreate1ordTFHeader.setText("Transfer Functions");
    this->ctrlCreate1ordTFHeader.add("cmdId_ctrl3DObj_create1ordTF");
    this->ctrlCreate1ordTFHeader.add("cmdId_ctrl3DObj_create2ordTF");

    cmds->toolBars[FuiMainWindow::CTRLCREATE] = {
      &this->ctrlCreateInputHeader,
      &this->ctrlCreateAmplifierHeader,
      &this->ctrlCreateComparatorHeader,
      &this->ctrlCreateIntegratorHeader,
      &this->ctrlCreateTimeDelayHeader,
      &this->ctrlCreateLogicalSwitchHeader,
      &this->ctrlCreateDeadZoneHeader,
      &this->ctrlCreatePidHeader,
      &this->ctrlCreatePlimIlimDHeader,
      &this->ctrlCreateRealPoleHeader,
      &this->ctrlCreate1ordTFHeader
    };
  }
  else {
    cmds->toolBars[FuiMainWindow::CTRLCREATE].clear();
    Fui::getMainWindow()->removeToolBar(FuiMainWindow::CTRLCREATE);
  }

  //CTRL MODELLING TOOLBAR
  if (FapLicenseManager::hasFeature("FA-CTR"))
    cmds->toolBars[FuiMainWindow::CTRLMODELLINGTOOLS] = {
      FFuaCmdItem::getCmdItem("cmdId_ctrl3DObj_rotate"),
      FFuaCmdItem::getCmdItem("cmdId_ctrl3DObj_addPoint"),
      FFuaCmdItem::getCmdItem("cmdId_ctrl3DObj_removePoint"),
      FFuaCmdItem::getCmdItem("cmdId_ctrl_gridSnap")
    };
  else {
    cmds->toolBars[FuiMainWindow::CTRLMODELLINGTOOLS].clear();
    Fui::getMainWindow()->removeToolBar(FuiMainWindow::CTRLMODELLINGTOOLS);
  }

  return cmds;
}
//----------------------------------------------------------------------------

void FapUAMainWindow::finishUI()
{
  FapFileCmds::exit();
}
