#include <iostream>
#include <string>

#include "TEnv.h"
#include "include/MomentumCorrection.h"

using namespace std;

int main(int argc, const char** argv) {
    if (argc < 5) {
        cout << "Usage: " << endl;
        cout << argv[0]
             << " <config.txt> <raw pt> <raw eta> <raw phi> [<vartype>] "
                "[<binsyst>] [<ptTrue>]"
             << endl;
        return 0;
    }

    string conffile(argv[1]);
    float pt = atof(argv[2]);
    float eta = atof(argv[3]);
    float phi = atof(argv[4]);
    MomentumCorrection::VariationType var =
        MomentumCorrection::VariationType::Nominal;
    if (argc > 5)
        var = MomentumCorrection::toEnum(argv[5]);
    int binsyst = -1;
    if (argc > 6)
        binsyst = atoi(argv[6]);
    float ptTrue = pt;
    if (argc > 7)
        ptTrue = atof(argv[7]);

    cout << "config: " << conffile << endl;
    cout << "pt: " << pt << endl;
    cout << "eta: " << eta << endl;
    cout << "phi: " << phi << endl;

    TEnv conf(conffile.c_str());
    string corrfile = conf.GetValue("file", "/path/to/correction/file.root");
    bool isMC = conf.GetValue("isMC", 0);
    string cortype = conf.GetValue("correctiontype", "MCP");
    string suffix = conf.GetValue("suffix", "");
    MomentumCorrection::ScaleCorrectionType stype =
        (cortype == "ErrorScaling" ? MomentumCorrection::DataRel
                                   : MomentumCorrection::MCRel);
    MomentumCorrection::ResolutionCorrectionType rtype =
        MomentumCorrection::ResolutionCorrectionType::Tracker;
    int seed = conf.GetValue("seed", -1);

    MomentumCorrection tool;
    cout << "tool.initialize(" << corrfile << ", " << stype << ", " << rtype
         << " , " << isMC << " , " << cortype << ", " << suffix << ")" << endl;
    tool.initialize(corrfile, stype, rtype, isMC, cortype, suffix);

    cout << "getScale: " << tool.getScale(eta, phi, var, binsyst) << endl;
    cout << "getScale (step 2): " << tool.getScale(eta, phi, var, binsyst, true)
         << endl;
    cout << "getEloss: " << tool.getEloss(eta) << endl;
    cout << "getShift: " << tool.getShift(eta, phi, var, binsyst) << endl;
    cout << "getScaleCorrection: "
         << tool.getScaleCorrection(pt, eta, phi, var, binsyst) << endl;
    cout << "getResolution: " << tool.getResolution(pt, eta, phi, var, binsyst)
         << endl;
    cout << "getResolution (step 2): "
         << tool.getResolution(pt, eta, phi, var, binsyst, true) << endl;
    cout << "getErrorScaleCorr: "
         << tool.getErrorScaleCorr(pt, eta, var, binsyst, ptTrue) << endl;
    cout << "getResolutionCorrection: "
         << tool.getResolutionCorrection(pt, eta, phi, var, binsyst, seed,
                                         ptTrue)
         << endl;
    cout << "getSystVariationWeight: "
         << tool.getSystVariationWeight(pt, eta, phi, var, binsyst) << endl;
}