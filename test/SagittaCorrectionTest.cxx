#include <iostream>
#include <string>

#include "TEnv.h"
#include "include/SagittaCorrection.h"

using namespace std;

int main(int argc, const char** argv) {
    if (argc < 6) {
        cout << "Usage: " << endl;
        cout << argv[0]
             << " <config.txt> <raw pt> <raw eta> <raw phi> <charge> "
                "[<vartype>] [<binsyst>]"
             << endl;
        return 0;
    }

    string conffile(argv[1]);
    float pt = atof(argv[2]);
    float eta = atof(argv[3]);
    float phi = atof(argv[4]);
    int charge = atoi(argv[5]);
    SagittaCorrection::VariationType var =
        SagittaCorrection::VariationType::Nominal;
    if (argc > 6)
        var = SagittaCorrection::toEnum(argv[6]);
    int binsyst = -1;
    if (argc > 7)
        binsyst = atoi(argv[7]);

    cout << "config: " << conffile << endl;
    cout << "pt: " << pt << endl;
    cout << "eta: " << eta << endl;
    cout << "phi: " << phi << endl;
    cout << "charge: " << charge << endl;

    TEnv conf(conffile.c_str());
    string corrfile = conf.GetValue("file", "/path/to/correction/file.root");
    bool applyOnData = conf.GetValue("applyOnData", 1);
    bool isMC = conf.GetValue("isMC", 0);
    string cortype = conf.GetValue("calibrationtype", "MCP");
    string histo_name_Sagitta =
        conf.GetValue("histo_name_Sagitta", "sagitta_bias");
    string histo_name_uncOffset =
        conf.GetValue("histo_name_uncOffset", "uncOffset");

    SagittaCorrection tool;
    cout << "tool.initialize(" << corrfile << ", " << histo_name_Sagitta << ", "
         << histo_name_uncOffset << ", " << cortype << ", " << applyOnData
         << ")" << endl;
    tool.initialize(corrfile, histo_name_Sagitta, histo_name_uncOffset, cortype,
                    applyOnData);

    cout << "getSagittaBias: " << tool.getSagittaBias(eta, phi) << endl;
    cout << "getSagittaBias (step 2): " << tool.getSagittaBias(eta, phi, 2)
         << endl;
    cout << "getSagittaCorrection: "
         << tool.getSagittaCorrection(pt, eta, phi, charge, isMC, var, binsyst)
         << endl;
    cout << "getDeltaBin: " << tool.getDeltaBin(eta, phi) << endl;

    tool.finalize();
}