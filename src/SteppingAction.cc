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
/// \file electromagnetic/TestEm11/src/SteppingAction.cc
/// \brief Implementation of the SteppingAction class
//
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "SteppingAction.hh"
#include "DetectorConstruction.hh"
#include "EventAction.hh"
#include "Run.hh"
#include "HistoManager.hh"

#include "G4SteppingManager.hh"
#include "G4RunManager.hh"
#include "Randomize.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

SteppingAction::SteppingAction(DetectorConstruction* det, EventAction* event)
:G4UserSteppingAction(),fDetector(det), fEventAction(event)
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

SteppingAction::~SteppingAction()
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void SteppingAction::UserSteppingAction(const G4Step* step)
{
 G4String volume_name = step->GetTrack()->GetVolume()->GetName();
 G4double edep = step->GetTotalEnergyDeposit();
 if (edep <= 0.) return;

 G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
 
 //longitudinal profile of deposited energy
 //randomize point of energy deposotion
 //
 G4StepPoint* prePoint  = step->GetPreStepPoint();
 G4StepPoint* postPoint = step->GetPostStepPoint(); 
 G4ThreeVector P1 = prePoint ->GetPosition();
 G4ThreeVector P2 = postPoint->GetPosition();
 G4ThreeVector point = P1 + G4UniformRand()*(P2 - P1);
 if (step->GetTrack()->GetDefinition()->GetPDGCharge() == 0.) point = P2;
 G4double x = point.x();
 G4double xshifted = x + 0.5*fDetector->GetAbsorSizeX();
// analysisManager->FillH1(1, xshifted, edep);
    
 // Y(up)-----> X
 //  |
 //  |
 // \ /
 //  Z
 G4ThreeVector momentum = prePoint->GetMomentum();
    G4ThreeVector momentum_dir = step->GetTrack()->GetMomentumDirection();
    G4double theta = std::acos(momentum.x()/momentum.mag());;
//    G4double theta;
    if ( (momentum.mag() !=0) && (volume_name == "pDetector") )
    {
//        theta = momentum_dir.x();
        fEventAction->AddEdep (0 , edep  );
        fEventAction->AddTheta(0 , theta );
	fEventAction->AddPosX (0, P2.x());
	fEventAction->AddPosY (0, P2.y());
	fEventAction->AddPosZ (0, P2.z());
    }
 G4double phi   = atan(momentum.y()/momentum.z());
    
 // FWHM = 4e-2 (dE); 1 mm (position); 1e-1 (momentum)
 // sigma = FWHM/(2sqrt(2log(2))
 G4double dedep = 4e-2/(2*sqrt(2*log(2)))*edep;
 G4double edep_res = G4RandGauss::shoot( edep, dedep );

// G4double dmomx = 1e-4/(2*sqrt(2*log(2)))*momentum.x();
// G4double momx_res = G4RandGauss::shoot( momentum.x(), dmomx );
// G4double dmomy = 1e-4/(2*sqrt(2*log(2)))*momentum.y();
// G4double momy_res = G4RandGauss::shoot( momentum.y(), dmomy );
// G4double dmomz = 1e-4/(2*sqrt(2*log(2)))*momentum.z();
// G4double momz_res = G4RandGauss::shoot( momentum.z(), dmomz );
// G4double mom_res = sqrt(momx_res*momx_res + momy_res*momy_res * momz_res*momz_res);
//// G4double theta_res = acos(momx_res/mom_res);
// G4double theta_res = G4RandGauss::shoot( theta, 1.e-3*CLHEP::radian );
//
// G4double dpos = 4e-2/(2*sqrt(2*log(2)))*P2.z();
// G4double posz_res = G4RandGauss::shoot( P2.z(), 2*CLHEP::mm );

 //"normalized" histogram
 // 
 Run* run
   = static_cast<Run*>(
       G4RunManager::GetRunManager()->GetNonConstCurrentRun());
 G4int iabs = prePoint->GetTouchableHandle()->GetCopyNumber(0);
 G4double csdaRange  = run->GetCsdaRange(iabs);
 if (csdaRange > 0.) { 
   G4double density = fDetector->GetAbsorMaterial(iabs)->GetDensity();
   G4double xfront  = fDetector->GetXfront(iabs);
   G4double xfrontNorm = run->GetXfrontNorm(iabs);
   G4double xnorm = xfrontNorm + (x - xfront)/csdaRange;
//   analysisManager->FillH1(8, xnorm, edep/(csdaRange*density));
 }
 
 //total energy deposit in absorber
 //
//    if (step->GetTrack()->GetTrackID() == 1)
//    {
//        if ( volume_name == "G4_Au")     fEventAction->AddEdep (0 , edep  );
//        if ( volume_name == "pDetector") fEventAction->AddTheta(1, theta );
//    }

 //step size of primary particle or charged secondaries
 //
// G4double steplen = step->GetStepLength();
// const G4Track* track = step->GetTrack();
// if      (track->GetTrackID() == 1) analysisManager->FillH1(4, steplen);
// else if (track->GetDefinition()->GetPDGCharge() != 0.)
//                                    analysisManager->FillH1(7, steplen);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

