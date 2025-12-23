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
/// \file electromagnetic/TestEm11/src/HistoManager.cc
/// \brief Implementation of the HistoManager class
//
//
// 
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "HistoManager.hh"
#include "DetectorConstruction.hh"
#include "G4UnitsTable.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

HistoManager::HistoManager()
  : fFileName("testem11")
{
  Book();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

HistoManager::~HistoManager()
{
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void HistoManager::Book()
{
        // Create or get analysis manager
        // The choice of analysis technology is done via selection of a namespace
        // in HistoManager.hh
    G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
    //analysisManager->SetDefaultFileType("root");
    analysisManager->SetFileName(fFileName);
    analysisManager->SetVerboseLevel(1);
    analysisManager->SetActivation(true);
    analysisManager->SetNtupleMerging(true);
    
    // Define histograms start values
    const G4int kMaxHisto = 10;
    const G4String id[] = {
        "0" , "1", "2", "3", "4", "5", "6", "7", "8", "9",
        "10","11","12","13","14","15","16","17","18","19",
        "20","21","22","23","24","25","26","27","28","29",
        "30","31","32","33","34","35","36","37","38","39",
        "40","41","42","43","44","45","46","47","48","49"
        "50","51","52","53","54","55","56","57","58","59",
        "60","61","62","63","64","65","66","67","68","69",
        "70","71","72","73","74","75","76","77","78","79",
        "80","81","82","83","84","85","86","87","88","89",
        "90","91","92","93","94","95","96","97","98","99",
        "100","101","102","103","104","105","106","107","108","109",
        "110","111","112","113","114","115","116","117","118","119",
        "120","121","122","123","124","125","126","127","128","129",
        "130","131","132","133","134","135","136","137","138","139"
    };
    
    const G4String title[] =
    {
            // Previous Histograms
        "Energy deposit in Detector",                                        //0
        "Angular distribution from Detector",                                        //1
        "dummy",                                        //2
        "dummy",                                        //3
        "dummy",                                        //4
        "dummy",                                        //5
        "dummy",                                        //6
        "dummy",                                        //7
        "dummy",                                        //8
        "dummy"                                         //9
        "dummy",                                        //10
                                                        // Segmeted Target Histograms
        "Energy deposit in Target",                                        //11 --> 10
        "Energy Deposit in Si0",                        //12 --> 11
        "Angular Distribution",                                        //13 --> 12
        "Energy Deposit in Be0",                        //14 --> 13
        "dummy",                                        //15 --> 14
        "Energy Deposit in Si1",                        //16 --> 15
        "dummy",                                        //17 --> 16
        "Energy Deposit in Be1",                        //18 --> 17
        "dummy",                                        //19 --> 18
        "Energy Deposit in Si2",                        //20 --> 19
        "dummy",                                        //21 --> 20
        "Energy Deposit in B2",                         //22 --> 21
        "dummy",                                        //23 --> 22
        "Energy Deposit in Si3",                        //24 --> 23
        "dummy",                                        //25 --> 24
        "dummy",                                        //26 --> 25
        "dummy",                                        //27 --> 26
        "dummy",                                        //28 --> 27
        "dummy",                                        //29 --> 28
        "dummy",                                        //20 --> 29
        "dummy",                                        //31 --> 30
        "Transverse Position in Si0",                   //32 --> 31
        "dummy",                                        //33 --> 32
        "Transverse Position in Be0",                   //34 --> 33
        "dummy",                                        //35 --> 34
        "Transverse Position in Si1",                   //36 --> 35
        "dummy",                                        //37 --> 36
        "Transverse Position in Be1",                   //38 --> 37
        "dummy",                                        //39 --> 38
        "Transverse Position in Si2",                   //40 --> 39
        "dummy",                                        //41 --> 30
        "Transverse Position in Be2",                   //42 --> 41
        "dummy",                                        //43 --> 42
        "Transverse Position in Si3",                   //44 --> 43
        "dummy",                                        //45 --> 44
        "dummy",                                        //46 --> 45
        "dummy",                                        //47 --> 46
        "dummy",                                        //48 --> 47
        "dummy",                                        //49 --> 48
        "dummy",                                        //50 --> 49
        "dummy",                                        //51 --> 50
        "Theta in Si0",                                 //52 --> 51
        "dummy",                                        //53 --> 52
        "Theta in Be0",                                 //54 --> 53
        "dummy",                                        //55 --> 54
        "Theta in Si1",                                 //56 --> 55
        "dummy",                                        //57 --> 56
        "Theta in Be1",                                 //58 --> 57
        "dummy",                                        //59 --> 58
        "Theta in Si2",                                 //60 --> 59
        "dummy",                                        //61 --> 60
        "Theta in Be2",                                 //62 --> 61
        "dummy",                                        //63 --> 62
        "Theta in Si3",                                 //64 --> 63
        "dummy",                                        //65 --> 64
        "dummy",                                        //66 --> 65
        "dummy",                                        //67 --> 66
        "dummy",                                        //68 --> 67
        "dummy",                                        //69 --> 68
        "dummy",                                        //70 --> 69
        "dummy",                                        //71 --> 70
        "Phi in Si0",                                   //72 --> 71
        "dummy",                                        //73 --> 72
        "Phi in Be0",                                   //74 --> 73
        "dummy",                                        //75 --> 74
        "Phi in Si1",                                   //76 --> 75
        "dummy",                                        //77 --> 76
        "Phi in Be1",                                   //78 --> 77
        "dummy",                                        //79 --> 78
        "Phi in Si2",                                   //80 --> 79
        "dummy",                                        //81 --> 80
        "Phi in Be2",                                   //82 --> 81
        "dummy",                                        //83 --> 82
        "Phi in Si3",                                   //84 --> 83
        "dummy",                                        //85 --> 84
        "dummy",                                        //86 --> 85
        "dummy",                                        //87 --> 86
        "dummy",                                        //88 --> 87
        "dummy",                                        //89 --> 88
        "dummy",                                        //90 --> 89
        "dummy",                                        //91 --> 90
        "Transverse Position_res in Si0",               //92 --> 91
        "dummy",                                        //93 --> 92
        "Transverse Position_res in Be0",               //94 --> 93
        "dummy",                                        //95 --> 94
        "Transverse Position_res in Si1",               //96 --> 95
        "dummy",                                        //97 --> 96
        "Transverse Position_res in Be1",               //98 --> 97
        "dummy",                                        //99 --> 98
        "Transverse Position_res in Si2",               //100 --> 99
        "dummy",                                        //101 --> 100
        "Transverse Position_res in Be2",               //102 --> 101
        "dummy",                                        //103 --> 102
        "Transverse Position_res in Si3",               //104 --> 103
        "dummy",                                        //105 --> 104
        "dummy",                                        //106 --> 105
        "dummy",                                        //107 --> 106
        "dummy",                                        //108 --> 107
        "dummy",                                        //109 --> 108
        "dummy",                                        //110 --> 109
        "dummy",                                        //111 --> 110
        "Theta_res in Si0",                             //112 --> 111
        "dummy",                                        //113 --> 112
        "Theta_res in Be0",                             //114 --> 113
        "dummy",                                        //115 --> 114
        "Theta_res in Si1",                             //116 --> 115
        "dummy",                                        //117 --> 116
        "Theta_res in Be1",                             //118 --> 117
        "dummy",                                        //119 --> 118
        "Theta_res in Si2",                             //120 --> 119
        "dummy",                                        //121 --> 120
        "Theta_res in Be2",                             //122 --> 121
        "dummy",                                        //123 --> 122
        "Theta_res in Si3",                             //124 --> 123
        "dummy",                                        //125 --> 124
        "dummy",                                        //126 --> 125
        "dummy",                                        //127 --> 126
        "dummy",                                        //128 --> 127
        "dummy",                                        //129 --> 128
        "dummy",                                        //130 --> 129
    };
    
        // Default values (to be reset via /analysis/h1/set command)
    G4int nbins = 100;
    G4double vmin = 0.;
    G4double vmax = 100.;
    
        // Create all histograms as inactivated
        // as we have not yet set nbins, vmin, vmax
    for (G4int k=0; k<=kMaxHisto; k++) {
        G4int ih = analysisManager->CreateH1(id[k], title[k], nbins, vmin, vmax);
        analysisManager->SetH1Activation(ih, false);
    }
    
//          G4String title2;
//          for (G4int k=1; k<kMaxAbsor; k++) {
//            title2 = "Edep in absorber " + id[k];
//            G4int ih
//              = analysisManager->CreateH1(id[kMaxHisto+k], title2, nbins, vmin, vmax);
//            analysisManager->SetH1Activation(ih, false);
//          }
//    G4int ih;
//    ih = analysisManager->CreateH1(id[0], "Energy deposit in Target", nbins, vmin, vmax);
//    analysisManager->SetH1Activation(ih, false);
//    ih = analysisManager->CreateH1(id[1], "Angular distribution", nbins, vmin, vmax);
//    analysisManager->SetH1Activation(ih, false);
//
//
    G4String title_abs;
    G4int ih_abs;
//
    for (G4int k=0; k<kMaxAbsor; k++) {
        title_abs = "Edep in absorber " + id[k];
        ih_abs = analysisManager->CreateH1(id[10+k], title_abs, nbins, vmin, vmax);
        analysisManager->SetH1Activation(ih_abs, false);
    }
//
//    for (G4int k=0; k<kMaxAbsor; k++) {
//        title_abs = "Position Z in absorber " + id[k];
//        ih_abs = analysisManager->CreateH1(id[30+k], title_abs, nbins, vmin, vmax);
//        analysisManager->SetH1Activation(ih_abs, false);
//    }
//
//    for (G4int k=0; k<kMaxAbsor; k++) {
//        title_abs = "Theta in absorber " + id[k];
//        ih_abs = analysisManager->CreateH1(id[50+k], title_abs, nbins, vmin, vmax);
//        analysisManager->SetH1Activation(ih_abs, false);
//    }
//
//    for (G4int k=0; k<kMaxAbsor; k++) {
//          title_abs = "Phi in absorber " + id[k];
//          ih_abs = analysisManager->CreateH1(id[70+k], title_abs, nbins, vmin, vmax);
//          analysisManager->SetH1Activation(ih_abs, false);
//    }
    
            analysisManager->SetNtupleDirectoryName("ntuple");
////            analysisManager->SetFirstNtupleId(1);
            analysisManager->CreateNtuple("t", "G4Rutherford Ntuple");
	    analysisManager->CreateNtupleDColumn("Edep");	//column 0
            analysisManager->CreateNtupleDColumn("Angle");	//column 1
	    analysisManager->CreateNtupleDColumn("x");		//column 2
	    analysisManager->CreateNtupleDColumn("y");		//column 3
	    analysisManager->CreateNtupleDColumn("z");		//column 4
            analysisManager->FinishNtuple();

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
