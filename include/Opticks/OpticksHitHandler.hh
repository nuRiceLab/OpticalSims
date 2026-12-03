//
// Created by ilker on 10/30/25.
//

#ifndef GDMLOPTICKS_OPTICKSHITHANDLER_HH
#define GDMLOPTICKS_OPTICKSHITHANDLER_HH

#include "G4Threading.hh"
#include "G4AutoLock.hh"
#include "G4ThreeVector.hh"

// Opticks headers
#include "SEvt.hh"
#include "G4CXOpticks.hh"
#include "OpticksPhoton.hh"
#include "OpticksGenstep.h"
#include "QSim.hh"

class OpticksHitHandler {
    public:

        struct OpticksHit{
            G4int hit_id;
            G4int sensor_id;
            G4double time;
            G4double x,y,z;
            G4double momx,momy,momz;
            G4double polx,poly,polz;
            G4double wavelength;
            G4double boundary;
        };
        OpticksHitHandler();
        ~OpticksHitHandler();

        void CollectHits();
        void AddHits();
        void SaveHits();
        std::vector<sphoton>& GetSphotons();
        void PrepPrimPhotons(const std::vector<sphoton>& sphts);
        void setPrimPhotons(std::vector<sphoton>&& sphts);
        void ClearPrimPhotons();
        void ClearAllBuffers();
        void PrimPhotonBatcher(int eventID);
        void Simulate(int eventID);
        void setVerbose(G4bool verbose){fVerbose=verbose;};
    private:
        std::vector<sphoton> sphotons,sphits;
        std::vector<OpticksHit> hits;
        G4bool fVerbose;


};
extern thread_local OpticksHitHandler OHitHandler;


#endif //GDMLOPTICKS_OPTICKSHITHANDLER_HH
