#include <iostream>
#include <string>

#include "TEnv.h"
#include "TLorentzVector.h"
#include "include/WeakModeCorrection.h"

using namespace std;

int main(int argc, const char** argv) {
    if (argc < 5) {
        cout << "Usage: " << endl;
        cout << argv[0]
             << " <config.txt> <raw pt> <raw eta> <raw phi> [<mu mass>]"
             << endl;
        return 0;
    }

    string conffile(argv[1]);
    float pt = atof(argv[2]);
    float eta = atof(argv[3]);
    float phi = atof(argv[4]);
    float mass = 105.6583755;
    if (argc > 5)
        mass = atof(argv[5]);

    cout << "config: " << conffile << endl;
    cout << "pt: " << pt << endl;
    cout << "eta: " << eta << endl;
    cout << "phi: " << phi << endl;
    cout << "mu mass: " << mass << endl;

    TEnv conf(conffile.c_str());
    string corrfile = conf.GetValue("file", "/path/to/correction/file.root");
    string tracktype = conf.GetValue("tracktype", "ID");
    bool applyOnData = conf.GetValue("applyOnData", 1);
    bool isMC = conf.GetValue("isMC", 0);

    WeakModeCorrection tool;
    cout << "tool.initialize(" << corrfile << ", " << tracktype << ", " << isMC
         << ", " << applyOnData << ")" << endl;
    tool.initialize(corrfile, tracktype, isMC, applyOnData);

    TLorentzVector mu;
    mu.SetPtEtaPhiM(pt, eta, phi, mass);
    cout << "Before: pt=" << mu.Pt() << " eta=" << mu.Eta()
         << " phi=" << mu.Phi() << endl;
    mu = tool.correct(mu);
    cout << "After: pt=" << mu.Pt() << " eta=" << mu.Eta()
         << " phi=" << mu.Phi() << endl;
}