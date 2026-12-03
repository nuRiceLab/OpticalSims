//
// Created by ilker on 10/22/25.
//

#ifndef GDMLOPTICKS_EVENTACTION_HH
#define GDMLOPTICKS_EVENTACTION_HH

#include "G4UserEventAction.hh"
#include "globals.hh"
class G4Event;

class EventAction : public G4UserEventAction
{
public:
    EventAction();
    ~EventAction();
    void BeginOfEventAction(const G4Event*) override;
    void EndOfEventAction(const G4Event*) override;
private:
    std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
};


#endif //GDMLOPTICKS_EVENTACTION_HH