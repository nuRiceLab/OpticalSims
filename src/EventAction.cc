//
// Created by ilker on 10/22/25.
//

#include "EventAction.hh"

#include <G4AnalysisManager.hh>
#include <G4AutoLock.hh>
#include "G4Event.hh"
#include "include/config.h"
#include "globals.hh"
#include "G4Threading.hh"
#include "SensitiveDetector.hh"
#include "ArapucaHit.hh"
#include "AnalysisManagerHelper.hh"

#include "include/config.h"

#if defined(With_Opticks) || defined(With_Simphony) || defined(With_RiceOpticks)
#include "SEvt.hh"
#include "G4CXOpticks.hh"
#include "Opticks/OpticksHitHandler.hh"
namespace
{
    G4Mutex opticks_mt = G4MUTEX_INITIALIZER;
}
#endif

EventAction::EventAction() : G4UserEventAction()
{
}

EventAction::~EventAction()
{
}

void EventAction::BeginOfEventAction(const G4Event* event)
{
    G4cout << "Begin event " << event->GetEventID() << G4endl;
    startTime = std::chrono::high_resolution_clock::now();
}

void EventAction::EndOfEventAction(const G4Event* event)
{
    G4int evtID = event->GetEventID();
    //auto analysisManager = G4AnalysisManager::Instance();


#if defined(With_Opticks) || defined(With_Simphony) || defined(With_RiceOpticks)
    // Force Single Thread
    G4AutoLock lock(&opticks_mt);


    // Adding here the photon production
    int numSPhotons = OHitHandler.GetSphotons().size();

    // Simulate the Primary photons in GPU
    if (numSPhotons > 0) OHitHandler.PrimPhotonBatcher(evtID);

    // Get event id and number of gensteps
    G4int ngenstep = SEvt::GetNumGenstepFromGenstep(0);


    if (ngenstep > 0)
    {
        G4cout << "Number of GenStep: " << ngenstep << G4endl;
        G4cout << "Number of Photons: " << SEvt::GetNumPhotonCollected(0) << G4endl;
        OHitHandler.Simulate(evtID);
    }
#endif
    // Instance for AnalysisHelper
    auto duration = std::chrono::high_resolution_clock::now() - startTime;
    auto EventTime = std::chrono::duration_cast<std::chrono::duration<double>>(duration).count();


    // Save Opticks Hits
#if defined(With_Opticks) || defined(With_Simphony) || defined(With_RiceOpticks)
    OHitHandler.SaveHits();
#endif


    // Save Photon Computation Time
    anaHelper->SetDuration(EventTime);

    // Save Photon info
    anaHelper->SavePhotonInfotoFile();

    /////// GEANT4 HITS ///////
    anaHelper->SaveG4HitsToFile();
    anaHelper->Reset();
    G4cout << "Event " << evtID << ", End Time " << EventTime << " seconds" << G4endl;
}
