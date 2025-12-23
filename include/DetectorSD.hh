#include "G4DataVector.hh"
#include "G4VSensitiveDetector.hh"
#include "DetectorHit.hh"// needs to be created

#include <vector>

class G4Step;
class G4HCofThisEvent;

class DetectorSD : public G4VSensitiveDetector {
public:
  DetectorSD(G4String name);
  virtual ~DetectorSD();

  virtual void Initialize(G4HCofThisEvent* );
  virtual G4bool ProcessHits(G4Step* aStep, G4TouchableHistory* );

  // A version of ProcessHits that keeps aStep constant
  G4bool ProcessHits_constStep(const G4Step*,
  			       G4TouchableHistory* );
  virtual void EndOfEvent(G4HCofThisEvent* );
  virtual void clear();
  void DrawAll();
  void PrintAll();

private:
  DetectorHitsCollection* fHitsCollection;
};// DetectorSD class
