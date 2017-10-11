#ifndef MINITREEMAKERCOMMON_H
#define MINITREEMAKERCOMMON_H
//#include "MiniTreeMaker.h"
  //Output tree variables

#include <string>
#include <map>


class MiniTreeMakerCommon {

  friend class MiniTreeMaker;
 public: 
  MiniTreeMakerCommon(){};
  virtual ~MiniTreeMakerCommon(){};
  
 private:
  double EventWeight;
  double vxp_z_0;
  int    npv;
  int    jet_n;
  int    mu_n;

  std::vector<double> * mu_pt;
  std::vector<double> * mu_eta;
  std::vector<double> * mu_phi;
  std::vector<double> * mu_d0sig;
  std::vector<double> * mu_charge;
  std::vector<double> * incl_mu_pt;
  std::vector<double> * incl_mu_eta;
  std::vector<double> * incl_mu_phi;
  std::vector<double> * mu_sf;
  std::vector<double> * mu_trigsf;
  std::vector<double> * mu_trigmceff;
  std::vector<bool> * mu_trigMatch;
  
  std::vector< std::map<std::string, float> > * mu_syspt_vec;
  std::vector< std::map<std::string, float> > * mu_syssf_vec;
  std::vector< std::map<std::string, float> > * mu_systrigsf_vec;
  
  std::vector<double> * el_pt;
  std::vector<double> * el_eta;
  std::vector<double> * el_phi;
  std::vector<double> * el_d0sig;
  std::vector<double> * el_recosf;
  std::vector<double> * el_idsf;
  std::vector<double> * el_charge;
  std::vector<double> * el_trigsf;
  std::vector<double> * el_trigmceff;
  std::vector<bool> * el_trigMatch;
  
  std::vector< std::map<std::string, float> > * el_syspt_vec;
  std::vector< std::map<std::string, float> > * el_sysrecosf_vec;
  std::vector< std::map<std::string, float> > * el_sysidsf_vec;
  std::vector< std::map<std::string, float> > * el_systrigsf_vec;

  std::map<std::string, float> u_et;
  std::map<std::string, float> u_phi;
  std::map<std::string, float> u_sumet;

  std::vector<double> * tlep_dressed_pt;
  std::vector<double> * tlep_dressed_eta;
  std::vector<double> * tlep_dressed_phi;
  std::vector<double> * tlep_dressed_e;
  std::vector<int> * tlep_dressed_pdgId;
  std::vector<double> * tlep_bare_pt;
  std::vector<double> * tlep_bare_eta;
  std::vector<double> * tlep_bare_phi;
  std::vector<double> * tlep_bare_e;
  std::vector<int> * tlep_bare_pdgId;
  std::vector<double> * tlep_born_pt;
  std::vector<double> * tlep_born_eta;
  std::vector<double> * tlep_born_phi;
  std::vector<double> * tlep_born_e;
  std::vector<int> * tlep_born_pdgId;
  std::vector<double> * tneutrino_pt;
  std::vector<double> * tneutrino_eta;
  std::vector<double> * tneutrino_phi;
  std::vector<double> * tneutrino_e;
  std::vector<int> * tneutrino_pdgId;
  std::vector<double> * tphoton_pt;
  std::vector<double> * tphoton_eta;
  std::vector<double> * tphoton_phi;
  std::vector<double> * tphoton_e;
  std::vector<double> * tjet_pt;
  std::vector<double> * tjet_eta;
  std::vector<double> * tjet_phi;
  std::vector<double> * tjet_e;
  
  int tparton_pdgId1;
  int tparton_pdgId2;
  

  int    el_n;
  bool   passTrigger_el;
  bool   passTrigger_mu;

  double   tboson_pt;
  double   tboson_eta;
  double   tboson_phi;
  double   tboson_e;
  int   tboson_pdgId;


 public:

  void clearVec(){
  mu_pt->clear();
  mu_eta->clear();
  mu_phi->clear();
  mu_d0sig->clear();
  mu_charge->clear();
  incl_mu_pt->clear();
  incl_mu_eta->clear();
  incl_mu_phi->clear();
  mu_trigsf->clear();
  mu_trigmceff->clear();
  mu_trigMatch->clear();
  mu_sf->clear();
  mu_syspt_vec->clear();
  mu_syssf_vec->clear();
  mu_systrigsf_vec->clear();
  
  el_pt->clear();
  el_eta->clear();
  el_phi->clear();
  el_d0sig->clear();
  el_trigsf->clear();
  el_trigmceff->clear();
  el_trigMatch->clear();
  el_recosf->clear();
  el_idsf->clear();
  el_charge->clear();

  u_et.clear();
  u_phi.clear();
  u_sumet.clear();

  tlep_dressed_pt->clear();
  tlep_dressed_eta->clear();
  tlep_dressed_phi->clear();
  tlep_dressed_e->clear();
  tlep_dressed_pdgId->clear();
  tlep_bare_pt->clear();
  tlep_bare_eta->clear();
  tlep_bare_phi->clear();
  tlep_bare_e->clear();
  tlep_bare_pdgId->clear();
  tlep_born_pt->clear();
  tlep_born_eta->clear();
  tlep_born_phi->clear();
  tlep_born_e->clear();
  tlep_born_pdgId->clear();
  tneutrino_pt->clear();
  tneutrino_eta->clear();
  tneutrino_phi->clear();
  tneutrino_e->clear();
  tneutrino_pdgId->clear();
  tphoton_pt->clear();
  tphoton_eta->clear();
  tphoton_phi->clear();
  tphoton_e->clear();
  tjet_pt->clear();
  tjet_eta->clear();
  tjet_phi->clear();
  tjet_e->clear();
  tparton_pdgId1 = -9999;
  tparton_pdgId2 = -9999;


  }
  
};

#endif //MINITREEMAKERCOMMON_H
