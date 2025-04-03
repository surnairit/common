#ifndef HistUtils_h
#define HistUtils_h

#include <string>

#include "TFile.h"
#include "TH2.h"

namespace HistUtils {
TH2D* Convert1DTo2D(TFile* file, std::string name, std::string suffix = "");

template <class T>
T* GetFromTFile(TFile* file, std::string name, std::string suffix = "") {
    if (!file || !file->IsOpen())
        return NULL;
    std::string histname_suffix = name + "_" + suffix;
    T* h1 = (T*)file->Get(histname_suffix.c_str());
    if (!h1)
        h1 = (T*)file->Get(name.c_str());
    if (!h1)
        return NULL;

    return h1;
}
}  // namespace HistUtils

#endif  // ifndef HistUtils_h
