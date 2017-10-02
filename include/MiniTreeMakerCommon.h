#ifndef MINITREEMAKERCOMMON_H
#define MINITREEMAKERCOMMON_H

  //Output tree variables

extern  double mw_EventWeight;
extern  double mw_vxp_z_0;
extern  int    mw_npv;
extern  int    mw_jet_n;
extern  int    mw_mu_n;
extern  std::vector<double> * mw_mu_pt;
extern  std::vector<double> * mw_mu_eta;
extern  std::vector<double> * mw_mu_phi;
extern  std::vector<double> * mw_mu_d0sig;
extern  std::vector<double> * mw_incl_mu_pt;
extern  std::vector<double> * mw_incl_mu_eta;
extern  std::vector<double> * mw_incl_mu_phi;

extern  std::vector< std::pair<float,std::string> > * mw_mu_syspt_vec;
extern  std::vector< std::pair<float,std::string> > * mw_mu_syssf_vec;
extern  std::vector< std::pair<float,std::string> > * mw_mu_systrigsf_vec;

extern  std::vector<double> * mw_el_d0sig;

extern  std::vector<double> * mw_tlep_dressed_pt;
extern  std::vector<double> * mw_tlep_dressed_eta;
extern  std::vector<double> * mw_tlep_dressed_phi;
extern  std::vector<double> * mw_tlep_dressed_e;
extern  std::vector<int> * mw_tlep_dressed_pdgId;
extern  std::vector<double> * mw_tlep_bare_pt;
extern  std::vector<double> * mw_tlep_bare_eta;
extern  std::vector<double> * mw_tlep_bare_phi;
extern  std::vector<double> * mw_tlep_bare_e;
extern  std::vector<int> * mw_tlep_bare_pdgId;
extern  std::vector<double> * mw_tlep_born_pt;
extern  std::vector<double> * mw_tlep_born_eta;
extern  std::vector<double> * mw_tlep_born_phi;
extern  std::vector<double> * mw_tlep_born_e;
extern  std::vector<int> * mw_tlep_born_pdgId;
extern  std::vector<double> * mw_tneutrino_pt;
extern  std::vector<double> * mw_tneutrino_eta;
extern  std::vector<double> * mw_tneutrino_phi;
extern  std::vector<double> * mw_tneutrino_e;
extern  std::vector<int> * mw_tneutrino_pdgId;
extern  std::vector<double> * mw_tphoton_pt;
extern  std::vector<double> * mw_tphoton_eta;
extern  std::vector<double> * mw_tphoton_phi;
extern  std::vector<double> * mw_tphoton_e;
extern  std::vector<double> * mw_tjet_pt;
extern  std::vector<double> * mw_tjet_eta;
extern  std::vector<double> * mw_tjet_phi;
extern  std::vector<double> * mw_tjet_e;
extern  std::vector<double> * mw_mu_sf;
extern  std::vector<double> * mw_mu_trigsf;

extern  int mw_tparton_pdgId1;
extern  int mw_tparton_pdgId2;


extern  double mw_mu_trigmceff;
extern  bool   mw_mu_trigMatch;
extern  int    mw_el_n;
extern  double mw_el_sf;
extern  double mw_el_trigmceff;
extern  double mw_el_trigsf;
extern  bool   mw_el_trigMatch;
extern  bool   mw_passTrigger_el;
extern  bool   mw_passTrigger_mu;
extern  double   mw_tboson_pt;
extern  double   mw_tboson_eta;
extern  double   mw_tboson_phi;
extern  double   mw_tboson_e;
extern  int   mw_tboson_pdgId;

#endif //MINITREEMAKERCOMMON_H
