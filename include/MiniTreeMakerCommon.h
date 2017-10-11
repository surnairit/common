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
  //eventwise variables
  std::map<std::string, float> EventWeight;
  double vxp_z_0;
  float    npv;
  float    nintime;
  float    bcid;
  float  actual_mu;
  bool   passTrigger_el;
  bool   passTrigger_mu;

  //muon kinematics and variables
  std::vector<double> * mu_pt;
  std::vector<double> * mu_eta;
  std::vector<double> * mu_phi;
  std::vector<double> * mu_charge;
  std::vector<double> * mu_d0sig;
  std::vector<double> * mu_delta_z0;
  std::vector<double> * mu_ptvarcone30;
  std::vector<double> * mu_topoetcone20;
  std::vector<double> * mu_idsf;
  std::vector<double> * mu_isosf;
  std::vector<double> * mu_trigsf;
  std::vector<double> * mu_trigmceff;
  std::vector<bool> * mu_trigMatch;
  std::vector<bool> * mu_inrecoil;
  
  //muon systematics
  std::vector< std::map<std::string, float> > * mu_syspt_vec;
  std::vector< std::map<std::string, float> > * mu_sysidsf_vec;
  std::vector< std::map<std::string, float> > * mu_sysisosf_vec;
  std::vector< std::map<std::string, float> > * mu_systrigsf_vec;
  
  //electron kinematics and variables
  std::vector<double> * el_pt;
  std::vector<double> * el_eta;
  std::vector<double> * el_phi;
  std::vector<double> * el_charge;
  std::vector<double> * el_d0sig;
  std::vector<double> * el_delta_z0;
  std::vector<double> * el_ptvarcone20;
  std::vector<double> * el_topoetcone20;
  std::vector<double> * el_recosf;
  std::vector<double> * el_idsf;
  std::vector<double> * el_isosf;
  std::vector<double> * el_trigsf;
  std::vector<double> * el_trigmceff;
  std::vector<bool> * el_trigMatch;
  std::vector<bool> * el_inrecoil;
  
  //electron systematics
  std::vector< std::map<std::string, float> > * el_syspt_vec;
  std::vector< std::map<std::string, float> > * el_sysrecosf_vec;
  std::vector< std::map<std::string, float> > * el_sysidsf_vec;
  std::vector< std::map<std::string, float> > * el_sysiso_vec;
  std::vector< std::map<std::string, float> > * el_systrigsf_vec;
  
  //recoil variables
  std::map<std::string, float> u_et;
  std::map<std::string, float> u_phi;
  std::map<std::string, float> u_sumet;
  std::vector<double> * incl_mu_pt;
  std::vector<double> * incl_mu_eta;
  std::vector<double> * incl_mu_phi;
  
  //truth variables
  //truth recoil
  std::map<std::string, float> tu_et;
  std::map<std::string, float> tu_phi;
  std::map<std::string, float> tu_sumet;
  //truth leptons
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
  //truth photons
  std::vector<double> * tphoton_pt;
  std::vector<double> * tphoton_eta;
  std::vector<double> * tphoton_phi;
  std::vector<double> * tphoton_e;
  //truth jets
  std::vector<double> * tjet_pt;
  std::vector<double> * tjet_eta;
  std::vector<double> * tjet_phi;
  std::vector<double> * tjet_e;
  //truth boson
  double   tboson_pt;
  double   tboson_eta;
  double   tboson_phi;
  double   tboson_e;
  int   tboson_pdgId;
  //incoming partons
  int tparton_pdgId1;
  int tparton_pdgId2;
  



 public:

  void clearVec(){
  
  EventWeight->clear();
  
  mu_pt->clear();
  mu_eta->clear();
  mu_phi->clear();
  mu_charge->clear();
  mu_d0sig->clear();
  mu_delta_z0->clear();
  mu_ptvarcone30->clear();
  mu_topoetcone20->clear();
  mu_idsf->clear();
  mu_isosf->clear();
  mu_trigsf->clear();
  mu_trigmceff->clear();
  mu_trigMatch->clear();
  mu_inrecoil->clear();
  mu_syspt_vec->clear();
  mu_sysidsf_vec->clear();
  mu_sysisosf_vec->clear();
  mu_systrigsf_vec->clear();
  
  el_pt->clear();
  el_eta->clear();
  el_phi->clear();
  el_charge->clear();
  el_d0sig->clear();
  el_delta_z0->clear();
  el_ptvarcone20->clear();
  el_topoetcone20->clear();
  el_recosf->clear();
  el_idsf->clear();
  el_isosf->clear();
  el_trigsf->clear();
  el_trigmceff->clear();
  el_trigMatch->clear();
  el_inrecoil->clear();
  
  el_syspt_vec->clear();
  el_sysrecosf_vec->clear();
  el_sysidsf_vec->clear();
  el_sysisosf_vec->clear();
  el_systrigsf_vec->clear();

  u_et.clear();
  u_phi.clear();
  u_sumet.clear();
  incl_mu_pt->clear();
  incl_mu_eta->clear();
  incl_mu_phi->clear();
  tu_et.clear();
  tu_phi.clear();
  tu_sumet.clear();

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
