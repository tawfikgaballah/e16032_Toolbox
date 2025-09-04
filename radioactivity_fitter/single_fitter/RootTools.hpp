// This script provides ports and tools
// for accessing data of any default ROOT type
// Author: Yongchi Xiao
// Date: 07/17/2019

#ifndef ROOTTOOLS_HPP
#define ROOTTOOLS_HPP

#include<cstdlib>

// headers needed
#include"Nuclei.hpp"
#include"TextTools.hpp"

using namespace std;

namespace roottools {
	Nucleus *GetNucleus(unsigned int Z, 
						unsigned int N, 
						const char* rootName = "nuclei_info_database.root"); 
	TH1D *GetDecayTimeDistribution(const char* fName,
								   const string nucleus);
}

Nucleus* roottools::GetNucleus(unsigned int Z = 11,
							   unsigned int N = 21,
							   const char* rootName = "nuclei_info_database.root") {
	TFile *inroot_ = new TFile(rootName, "READ");
	TTree *intree_ = (TTree*)inroot_->Get("nucleiInfo");
	Nucleus *nucl_ = new Nucleus();
	Nucleus *nucl_return = new Nucleus(); 
	// get branches
	TBranch *branch_ = intree_->GetBranch("nucl");
	branch_->SetAddress(&nucl_);

	// loop over entries
	bool found = false; 
	for(int ii = 0; ii < intree_->GetEntries(); ii++) {
		branch_->GetEvent(ii);
		if(Z == nucl_->Z
		   && N == nucl_->N) {
			nucl_return = nucl_;
			found = true; 
			break;
		}
	}

	if(!found) {
		printf("CANNOT FIND NUCLEUS WITH Z=%d, N=%d! Exiting...\n",
			   Z, N);
		exit(EXIT_FAILURE);		
	}
	return nucl_return;

	inroot_->Close();

	delete inroot_;
	delete intree_; 
}


TH1D* roottools::GetDecayTimeDistribution(const char *fName,
										  const string nucleus) {
	TH1D *hDecayTime_;
	bool found = false; 
	
	TFile *f = new TFile(fName, "READ");
	if(!f) {
		printf("CANNOT OPEN FILE %s, EXITING... \n", fName);
		exit(EXIT_FAILURE); 
	} else {
		unsigned int blobID = texttools::GetPIDBlobNumber(nucleus); 
		if(!f->Get(Form("hIonDecayTime[%d][%d]", blobID/10, blobID%10))) {
			printf("CANNOT FIND DECAY TIME DISTRIBUTION FOR %s, EXITING...\n",
				   nucleus.c_str());
			f->Close();

			delete f; 
			exit(EXIT_FAILURE); 
		} else {
			hDecayTime_ = new TH1D();
			hDecayTime_->Add((TH1D*)f->Get(Form("hIonDecayTime[%d][%d]", blobID/10, blobID%10)));
			found = true;
			f->Close();

			delete f; 
			return hDecayTime_; 
		}						
	}

	return 0; 	
}



#endif
