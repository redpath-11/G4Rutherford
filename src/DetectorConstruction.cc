//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
/// \file electromagnetic/TestEm11/src/DetectorConstruction.cc
/// \brief Implementation of the DetectorConstruction class
//
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "DetectorConstruction.hh"
#include "DetectorMessenger.hh"

#include "G4NistManager.hh"
#include "G4Material.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4PVReplica.hh"
#include "G4UniformMagField.hh"

#include "G4GeometryManager.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"

#include "G4UImanager.hh"
#include "G4UnitsTable.hh"
#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"
#include "G4GlobalMagFieldMessenger.hh"
#include "G4AutoDelete.hh"
#include "G4RunManager.hh"
#include <iomanip>

#include "G4VisAttributes.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorConstruction::DetectorConstruction()
:G4VUserDetectorConstruction(),fDefaultMaterial(0),fPhysiWorld(0),
 fDetectorMessenger(0)
{
  // default parameter values of the absorbers
  fNbOfAbsor = 2;
  fAbsorThickness[0] = 0*mm;        //dummy, for initialization   
  fAbsorThickness[1] = 1*mm;
  fAbsorSizeYZ       = 1.*mm;
  for (G4int iAbs=0; iAbs<kMaxAbsor; iAbs++) {
    fNbOfDivisions[iAbs]  = 1;
  }  
  ComputeParameters();

  // materials
  DefineMaterials();
  SetAbsorMaterial(0,"G4_Si");
  SetAbsorMaterial(1,"G4_PLASTIC_SC_VINYLTOLUENE");

  // create commands for interactive definition of the calorimeter
  fDetectorMessenger = new DetectorMessenger(this);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

DetectorConstruction::~DetectorConstruction()
{
  delete fDetectorMessenger;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::Construct()
{
  return ConstructVolumes();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::DefineMaterials()
{
  G4NistManager* man = G4NistManager::Instance();
  
  man->FindOrBuildMaterial("G4_Al");
  man->FindOrBuildMaterial("G4_Si");
  man->FindOrBuildMaterial("G4_Fe");
  man->FindOrBuildMaterial("G4_Cu");  
  man->FindOrBuildMaterial("G4_Ge");
  man->FindOrBuildMaterial("G4_Mo");
  man->FindOrBuildMaterial("G4_Ta");
  man->FindOrBuildMaterial("G4_W");
  man->FindOrBuildMaterial("G4_Au");
  man->FindOrBuildMaterial("G4_Pb");  
  man->FindOrBuildMaterial("G4_PbWO4");
  man->FindOrBuildMaterial("G4_SODIUM_IODIDE");
  
  man->FindOrBuildMaterial("G4_AIR");
  man->FindOrBuildMaterial("G4_WATER");
  
  G4Material * Plastic = man->FindOrBuildMaterial("G4_PLASTIC_SC_VINYLTOLUENE");
  G4Material * Aluminum = man->FindOrBuildMaterial("G4_Al");
  G4Material * Polonium = man->FindOrBuildMaterial("G4_Po");
  G4Material * Galactic = man->FindOrBuildMaterial("G4_Galactic");

  G4Element* H = man->FindOrBuildElement("H"); 
  G4Element* O = man->FindOrBuildElement("O");
  
  G4Material* H2O = 
  new G4Material("Water", 1.000*g/cm3, 2);
  H2O->AddElement(H, 2);
  H2O->AddElement(O, 1);
  H2O->GetIonisation()->SetMeanExcitationEnergy(78.0*eV);

  G4double density     = universe_mean_density;    //from PhysicalConstants.h
  G4double pressure    = 3.e-18*pascal;
  G4double temperature = 2.73*kelvin;
//  G4Material* Galactic =
//  new G4Material("Galactic", 1., 1.008e-10*g/mole, density,
//                             kStateGas,temperature,pressure);

  fDefaultMaterial = Galactic;
  fScatteringChamberMaterial = Plastic;
  fSourceMaterial = Polonium;
  fDetectorMaterial = Plastic;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::ComputeParameters()
{
  // Compute total thickness of absorbers
  fAbsorSizeX = 0.;
  for (G4int iAbs=1; iAbs<=fNbOfAbsor; iAbs++) {
    fAbsorSizeX += fAbsorThickness[iAbs];
  }

    fWorldSizeX  = 20.*cm;//fAbsorSizeX  ;//+ 1.*mm;
    fWorldSizeYZ = 20.*cm;//fAbsorSizeYZ ;//+ 1.*mm;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::ConstructVolumes()
{
  // complete the Calor parameters definition
  ComputeParameters();

  // Cleanup old geometry
  G4GeometryManager::GetInstance()->OpenGeometry();
  G4PhysicalVolumeStore::GetInstance()->Clean();
  G4LogicalVolumeStore::GetInstance()->Clean();
  G4SolidStore::GetInstance()->Clean();

  //
  // World
  //
  G4Box* solidWorld =
    new G4Box("World",                                             //name
               fWorldSizeX/2,fWorldSizeYZ/2,fWorldSizeYZ/2);       //size

  G4LogicalVolume* logicWorld =
    new G4LogicalVolume(solidWorld,              //solid
                        fDefaultMaterial,        //material
                        "World");                //name

  fPhysiWorld = 
    new G4PVPlacement(0,                        //no rotation
                        G4ThreeVector(),        //at (0,0,0)
                      logicWorld,               //logical volume
                      "World",                  //name
                       0,                       //mother volume
                       false,                   //no boolean operation
                       0);                      //copy number
                                 
    logicWorld->SetVisAttributes(G4VisAttributes::GetInvisible());

    G4double r_min, r_max, phi_min, phi_max;
    G4double tub_length;
    
    // --> scattering chamber outside wall
    r_min = 10.*cm;
    r_max = 10.5*cm;
    phi_min = 0.;
    phi_max = 360.*CLHEP::degree;
    tub_length = 10*cm;
    
    G4RotationMatrix rot_scattchamb  = G4RotationMatrix();
    rot_scattchamb.rotateX(90*deg);
    G4ThreeVector scatt_position = G4ThreeVector(0.,0.,0.);
    G4Transform3D transform_scattchamb = G4Transform3D(rot_scattchamb,scatt_position);
    
    auto solidScatteringChamber =
    new G4Tubs("ScatteringChamber",r_min,r_max,tub_length, phi_min, phi_max);

    auto logicScatteringChamber =
    new G4LogicalVolume(solidScatteringChamber,fDefaultMaterial,"lScatteringChamber");

    auto physicalScatteringChamber =
    new G4PVPlacement(transform_scattchamb,          //at (0,0,0)
                      logicScatteringChamber,               //logical volume
                      "pScatteringChamber",                  //name
                      logicWorld,                       //mother volume
                      false,                   //no boolean operation
                      0);

    logicScatteringChamber->SetVisAttributes(G4Colour::Grey());
//

// --> vacuum inside the scattering chamber
    G4RotationMatrix rot_scattchamb_vac  = G4RotationMatrix();
    rot_scattchamb_vac.rotateX(90*deg);
    G4ThreeVector scatt_position_vac = G4ThreeVector(0.,0.,0.);
    G4Transform3D transform_scattchamb_vac = G4Transform3D(rot_scattchamb_vac,scatt_position_vac);

    r_min = 0.*cm;
    r_max = 10*cm;
    phi_min = 0.;
    phi_max = 360.*CLHEP::degree;
    tub_length = 10*cm;

    auto solidScatteringChamber_vac =
    new G4Tubs("ScatteringChamber_vac",r_min,r_max,tub_length, phi_min, phi_max);

    auto logicScatteringChamber_vac =
    new G4LogicalVolume(solidScatteringChamber_vac,fDefaultMaterial,"lScatteringChamber_vac");

    auto physicalScatteringChamber_vac =
    new G4PVPlacement(transform_scattchamb_vac,          //at (0,0,0)
                      logicScatteringChamber_vac,               //logical volume
                      "pScatteringChamber_vac",                  //name
                      logicWorld,                       //mother volume
                      false,                   //no boolean operation
                      0);

    logicScatteringChamber_vac->SetVisAttributes(G4VisAttributes::GetInvisible());
    //
    // --> Alpha source
    r_min = 0.;
    r_max = 2.*mm;
    phi_min = 0.;
    phi_max = 360.*CLHEP::degree;
    tub_length = 1*mm;

    G4RotationMatrix rot_alphasource  = G4RotationMatrix();
    rot_alphasource.rotateY(90*deg);
    G4ThreeVector alphasource_position = G4ThreeVector(-3.5*cm,0.,0.);
    G4Transform3D transform_alphasource = G4Transform3D(rot_alphasource,alphasource_position);

    auto solidAlphaSource =
    new G4Tubs("AlphaSource",r_min,r_max,tub_length, phi_min, phi_max);

    auto logicAlphaSource =
    new G4LogicalVolume(solidAlphaSource,fSourceMaterial,"lAlphaSource");

    auto physicalAlphaSource =
    new G4PVPlacement(transform_alphasource,          //at (0,0,0)
                      logicAlphaSource,               //logical volume
                      "pAlphaSource",                  //name
                      logicScatteringChamber_vac,    //mother volume
                      false,                   //no boolean operation
                      0);

    logicAlphaSource->SetVisAttributes(G4Colour::Green());
    fXSourceFront = -3.5*cm + tub_length + 0.*mm;
    //
    // --> Source Holder
    r_min = 0.;
    r_max = 2.*mm;
    phi_min = 0.;
    phi_max = 360.*CLHEP::degree;
    tub_length = 5*mm;
    G4double sourceholder_offset = -7.5*cm - tub_length - 1*mm;

    G4RotationMatrix rot_sourceholder  = G4RotationMatrix();
    rot_sourceholder.rotateY(90*deg);
    G4ThreeVector sourceholder_position = G4ThreeVector(sourceholder_offset,0.,0.);
    G4Transform3D transform_sourceholder = G4Transform3D(rot_sourceholder,sourceholder_position);

    auto solidSourceHolder =
    new G4Tubs("SourceHolder",r_min,r_max,tub_length, phi_min, phi_max);

    auto logicSourceHolder =
    new G4LogicalVolume(solidSourceHolder,fSourceMaterial,"lSourceHolder");

    auto physicalSourceHolder =
    new G4PVPlacement(transform_sourceholder,          //at (0,0,0)
                      logicSourceHolder,               //logical volume
                      "pSourceHolder",                  //name
                      logicScatteringChamber_vac,    //mother volume
                      false,                   //no boolean operation
                      0);

    logicSourceHolder->SetVisAttributes(G4Colour::Grey());

    //
    // --> Detector
    G4bool cylindrical_flag = false;
    G4RotationMatrix rot_detector  = G4RotationMatrix();
    G4double detector_zpos;

    if (cylindrical_flag)
    {
        r_min = 0.;
        r_max = 2.*mm;
        phi_min = 0.;
        phi_max = 360.*CLHEP::degree;
        tub_length = 2.*cm;
        rot_detector.rotateY(90*deg);
        detector_zpos = 7.5*cm;
    }
    else
    {
        r_min = 7.45*cm;
        r_max = 7.55*cm;
        phi_min = -135.*CLHEP::degree;
        phi_max =  270.*CLHEP::degree;
        tub_length = 5.*mm;
        rot_detector.rotateX(0*deg);
        detector_zpos = 0*cm;
    }

    G4ThreeVector detector_position = G4ThreeVector(detector_zpos,0.,0.);
    G4Transform3D transform_detector = G4Transform3D(rot_detector,detector_position);

    auto solidDetector =
    new G4Tubs("Detector",r_min,r_max,tub_length, phi_min, phi_max);

    auto logicDetector =
    new G4LogicalVolume(solidDetector,fDetectorMaterial,"lDetector");

    auto physicalDetector =
    new G4PVPlacement(transform_detector,          //at (0,0,0)
                  logicDetector,               //logical volume
                  "pDetector",                  //name
                  logicScatteringChamber_vac,   //mother volume
                  false,                   //no boolean operation
                  0);

    logicDetector->SetVisAttributes(G4Colour::Red());
  //
  // Absorbers
  //
  fXfront[0] = -0.5*fAbsorSizeX;
  //
  for (G4int k=1; k<=fNbOfAbsor; k++) {
    G4Material* material = fAbsorMaterial[k];
    G4String matname = material->GetName();
      
    G4Box* solidAbsor =
      new G4Box(matname,fAbsorThickness[k]/2,fAbsorSizeYZ/2,fAbsorSizeYZ/2);

    G4LogicalVolume* logicAbsor =
      new G4LogicalVolume(solidAbsor,           // solid
                          material,             // material
                          matname);             // name
                                     
    fXfront[k] = fXfront[k-1] + fAbsorThickness[k-1];
    G4double xcenter = fXfront[k-1]+0.5*fAbsorThickness[k];
    G4ThreeVector position = G4ThreeVector(xcenter,0.,0.);
  
      new G4PVPlacement(0,                     //no rotation
                              position,        //position
                        logicAbsor,            //logical volume        
                        matname,               //name
                        logicScatteringChamber_vac,            //mother
                        false,                 //no boulean operat
                        k);                    //copy number
    
      if (matname == "Galactic")
          logicAbsor->SetVisAttributes(G4VisAttributes::GetInvisible());

    // divisions, if any
    //
    G4double LayerThickness = fAbsorThickness[k]/fNbOfDivisions[k];
    G4Box* solidLayer =   
      new G4Box(matname,LayerThickness/2,fAbsorSizeYZ/2,fAbsorSizeYZ/2);
                       
    G4LogicalVolume* logicLayer =
      new G4LogicalVolume(solidLayer,      //solid
                          material,        //material
                          matname);        //name
                                       
      new G4PVReplica(matname,             //name
                            logicLayer,    //logical volume
                            logicAbsor,    //mother
                      kXAxis,              //axis of replication
                      fNbOfDivisions[k],   //number of replica
                      LayerThickness);     //witdth of replica
      
    logicLayer->SetVisAttributes(G4Colour::Yellow());

  }

  PrintParameters();

  //always return the physical World
  //
  return fPhysiWorld;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::PrintParameters()
{
  G4cout << "\n-------------------------------------------------------------"
         << "\n ---> The Absorber is " << fNbOfAbsor << " layers of:";
  for (G4int i=1; i<=fNbOfAbsor; i++)
     {
      G4cout << "\n \t" << std::setw(12) << fAbsorMaterial[i]->GetName() <<": "
              << std::setw(6) << G4BestUnit(fAbsorThickness[i],"Length")
              << "  divided in " << fNbOfDivisions[i] << " slices";
     }
  G4cout << "\n-------------------------------------------------------------\n"
         << G4endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetNbOfAbsor(G4int ival)
{
  // set the number of Absorbers
  //
  if (ival < 1 || ival > (kMaxAbsor-1))
    { G4cout << "\n ---> warning from SetfNbOfAbsor: "
             << ival << " must be at least 1 and and most " << kMaxAbsor-1
             << ". Command refused" << G4endl;
      return;
    }
  fNbOfAbsor = ival;
  G4RunManager::GetRunManager()->ReinitializeGeometry();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetAbsorMaterial(G4int iabs,const G4String& material)
{
  // search the material by its name
  //
  if (iabs > fNbOfAbsor || iabs <= 0)
    { G4cout << "\n --->warning from SetfAbsorMaterial: absor number "
             << iabs << " out of range. Command refused" << G4endl;
      return;
    }

  G4Material* pttoMaterial = 
    G4NistManager::Instance()->FindOrBuildMaterial(material);
  if (pttoMaterial) {
      fAbsorMaterial[iabs] = pttoMaterial;
      G4RunManager::GetRunManager()->PhysicsHasBeenModified();
      G4cout << "\n " << pttoMaterial << G4endl; 
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetScatteringChamberMaterial(G4int iabs,const G4String& material)
{

  G4Material* pttoMaterial =
    G4NistManager::Instance()->FindOrBuildMaterial(material);
  if (pttoMaterial) {
      fScatteringChamberMaterial = pttoMaterial;
      G4RunManager::GetRunManager()->PhysicsHasBeenModified();
      G4cout << "\n " << pttoMaterial << G4endl;
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetAbsorThickness(G4int iabs,G4double val)
{
  // change Absorber thickness
  //
  if (iabs > fNbOfAbsor || iabs <= 0)
    { G4cout << "\n --->warning from SetfAbsorThickness: absor number "
             << iabs << " out of range. Command refused" << G4endl;
      return;
    }
  if (val <= DBL_MIN)
    { G4cout << "\n --->warning from SetfAbsorThickness: thickness "
             << val  << " out of range. Command refused" << G4endl;
      return;
    }
  fAbsorThickness[iabs] = val;
  G4RunManager::GetRunManager()->ReinitializeGeometry();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetAbsorSizeYZ(G4double val)
{
  // change the transverse size
  //
  if (val <= DBL_MIN)
    { G4cout << "\n --->warning from SetfAbsorSizeYZ: thickness "
             << val  << " out of range. Command refused" << G4endl;
      return;
    }
  fAbsorSizeYZ = val;
  G4RunManager::GetRunManager()->ReinitializeGeometry();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::SetNbOfDivisions(G4int iabs, G4int ival)
{
  // set the number of divisions
  //
  if (iabs > fNbOfAbsor || iabs < 1)
    { G4cout << "\n --->warning from SetNbOfDivisions: absor number "
             << iabs << " out of range. Command refused" << G4endl;
      return;
    }
      
  if (ival < 1)
    { G4cout << "\n --->warning from SetNbOfDivisions: "
             << ival << " must be at least 1. Command refused" << G4endl;
      return;
    }
  fNbOfDivisions[iabs] = ival;
  G4RunManager::GetRunManager()->ReinitializeGeometry();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::ConstructSDandField()
{
    if ( fFieldMessenger.Get() == 0 ) {
        // Create global magnetic field messenger.
        // Uniform magnetic field is then created automatically if
        // the field value is not zero.
        G4ThreeVector fieldValue = G4ThreeVector();
        G4GlobalMagFieldMessenger* msg =
        new G4GlobalMagFieldMessenger(fieldValue);
        //msg->SetVerboseLevel(1);
        G4AutoDelete::Register(msg);
        fFieldMessenger.Put( msg );
    }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

