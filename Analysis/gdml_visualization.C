// visualize_gdml.C
//
// Usage (from the shell):
//   root -l 'visualize_gdml.C("NoTPC.gdml")'
//   root -l 'visualize_gdml.C("NoTPC.gdml", 80, true)'   // 80% transparency + overlap check
//   root -l 'visualize_gdml.C("full.gdml", 70, false, false)'   // keep TPCs/wires visible
//
// What it does:
//   1. imports the GDML
//   2. counts the Arapuca frames and acceptance windows actually placed
//   3. optionally runs the overlap check and prints the result
//   4. hides the big containers (steel shell, gas argon, field cage, LAr volumes)
//   5. makes everything else transparent, but paints the optical volumes
//      opaque red (frames) and green (windows) so they cannot disappear
//   6. draws with OpenGL on a white background

#include <iostream>
#include "TGeoManager.h"
#include "TGeoVolume.h"
#include "TGeoNode.h"
#include "TGeoMaterial.h"
#include "TCollection.h"
#include "TObjArray.h"
#include "TString.h"
#include "TSystem.h"
#include "TVirtualPad.h"
#include "TVirtualViewer3D.h"
#include "TGLViewer.h"

// Count nodes whose volume name starts with a given prefix (recursive)
static void CountNodes(TGeoNode *node, const TString &p1, const TString &p2,
                       Long64_t &n1, Long64_t &n2)
{
    TString name = node->GetVolume()->GetName();
    if (name.BeginsWith(p1)) ++n1;
    if (name.BeginsWith(p2)) ++n2;
    for (Int_t i = 0; i < node->GetNdaughters(); ++i)
        CountNodes(node->GetDaughter(i), p1, p2, n1, n2);
}

static Bool_t IsOptical(const TString &n)
{
    return n.BeginsWith("volArapuca_") || n.BeginsWith("volOpDetSensitive_");
}

// TPC volumes, wire planes, individual wires and the (unused here) active volume.
// Names come from gen_TPC in the generator script: volTPC<Inner0|Inner1|Outer>,
// volTPCPlaneU/V/Y..., volTPCActive..., and the wire tubes "...WireU<i>" etc.
static Bool_t IsTPCOrWire(const TString &n)
{
    return n.BeginsWith("volTPC") || n.Contains("Wire");
}

// Containers to hide so the inside of the detector is visible
static Bool_t IsContainer(TGeoVolume *v)
{
    TString n = v->GetName();
    if (n == "volSteelShell" || n == "volGaseousArgon" || n == "volFieldCage")
        return kTRUE;
    if (v->GetMaterial()) {
        TString m = v->GetMaterial()->GetName();
        if (m.Contains("LAr") || m.Contains("Argon")) return kTRUE;
    }
    return kFALSE;
}

void visualize_gdml(const char *filename,
                    Int_t transparency = 70,
                    Bool_t checkOverlaps = kFALSE,
                    Bool_t hideWires = kTRUE)
{
    gSystem->Load("libGeom");
    gSystem->Load("libGdml");

    // 1. Import
    if (TGeoManager::Import(filename) == nullptr) {
        std::cerr << "Error: failed to import GDML file: " << filename << std::endl;
        return;
    }
    std::cout << "--- Loaded GDML: " << filename << std::endl;

    TGeoVolume *topVol = gGeoManager->GetTopVolume();
    if (!topVol) {
        std::cerr << "Error: top volume not found." << std::endl;
        return;
    }

    // 2. Count the optical detectors that are really placed
    Long64_t nFrames = 0, nWindows = 0;
    CountNodes(gGeoManager->GetTopNode(), "volArapuca_", "volOpDetSensitive_",
               nFrames, nWindows);
    std::cout << "--- Placed Arapuca frames : " << nFrames
              << "  (expect 1500 for the full geometry)" << std::endl;
    std::cout << "--- Placed OpDet windows  : " << nWindows
              << "  (expect 6000 for the full geometry)" << std::endl;

    // 3. Optional overlap check (can take a while for this geometry)
    if (checkOverlaps) {
        std::cout << "--- Running overlap check (1e-4 cm)..." << std::endl;
        gGeoManager->CheckOverlaps(1e-4);
        gGeoManager->PrintOverlaps();
    }

    // 4. Visibility depth: the optical volumes are placed a few levels down.
    //    Also raise ROOT's limit on drawn nodes (default 10000). When wires are
    //    placed, the node count explodes and the painter silently drops the
    //    smaller volumes, which can include the Arapuca plates.
    gGeoManager->SetVisLevel(6);
    gGeoManager->SetMaxVisNodes(1000000);

    // 5. Style every volume
    TIter next(gGeoManager->GetListOfVolumes());
    TGeoVolume *v;
    while ((v = (TGeoVolume *)next())) {
        TString n = v->GetName();

        if (IsOptical(n)) {
            Bool_t isFrame = n.BeginsWith("volArapuca_");
            Int_t col = isFrame ? kRed : (kGreen + 1);
            v->SetVisibility(kTRUE);
            v->SetLineColor(col);
            v->SetFillColor(col);
            v->SetTransparency(0);          // fully opaque
        } else if (IsContainer(v) || (hideWires && IsTPCOrWire(n))) {
            v->SetVisibility(kFALSE);       // hide big containers, TPCs and wires
        } else {
            v->SetTransparency(transparency);
            v->SetLineColor(kGray + 2);     // not black: black vanishes on a dark background
        }
    }

    // The world itself is not drawn
    topVol->SetVisibility(kFALSE);

    // 6. Draw
    topVol->Draw("ogl");

    TVirtualViewer3D *v3d = gPad ? gPad->GetViewer3D() : nullptr;
    TGLViewer *gl = dynamic_cast<TGLViewer *>(v3d);
    if (gl) gl->SetClearColor(kWhite);
}
