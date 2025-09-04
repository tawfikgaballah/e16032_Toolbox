// Author: Yongchi Xiao
// Date: 09/05/2019
// This script provides a useful tool to
// locate peaks in a 2d Dt. vs. Energy spectrum
// and get the time distribution gated on that
// peak;
// With this tool, one can tell whether or not
// a peak is the gamma transition of the nucleus
// of interest

#ifndef SELECTOR2_HPP
#define SELECTOR2_HPP

#include <iostream>
#include <iomanip>
#include <fstream>

// #include "container.hpp"

// #include"../Tools2.hpp"
// #include"/home/yongchi/nscl2018/e16032/process_root_files/CorrInspector/gamma-gamma/level_schemes/EfficiencyTools.hpp"

#define NUMPEAKS 4

TCanvas *c = new TCanvas("c", "", 1200, 500);
TPad *pSega = new TPad();
TH1D *h1Sega = new TH1D();
TPad *pResolution = new TPad();
TGraph *grResolution = new TGraph();
double resolution[NUMPEAKS] = {};

int numCandid = 0; 
double candidate[NUMPEAKS] = {}; 
TF1 *fPeak[NUMPEAKS] = {}; // there are five peaks: 351 keV, 511 keV, 788.7 keV, 1435.8 keV, 2614.5 keV
const double refPeak[NUMPEAKS] = {//351,
	511, 788.7, 1435.8, 2614.5};

// linear calibration
// TCanvas *cRegression = new TCanvas("cRegression", "", 600, 450);
TPad *pRegression = new TPad();
TGraph *grRegression = new TGraph();
TF1 *fLinear = new TF1();
double fitX[NUMPEAKS] = {};

// markers and tags
TPolyMarker *marker;
TLatex *tag; 

// static std::vector<double> slope;
// static std::vector<double> intercept;

namespace interactivetools {
	void DoCalibration(const int runNum,
					   const int chanNum); 
}

void interactivetools::DoCalibration(const int runNum,
									 const int chanNum) {
	
	if(!gPad) {
		Error("exec", "gPad is null, you are not supposed to run this macro");
        return;
    }

    TObject *select = gPad->GetSelected();
    if(!select) return;
    if(!select->InheritsFrom(TAxis::Class())) {// should be something on the axis                  
        gPad->SetUniqueID(0);
		return;
    }

    gPad->GetCanvas()->FeedbackMode(kTRUE);
    int event  = gPad->GetEvent(); // value from the keyboard                                                                     
    int eventX = gPad->GetEventX();

	// click the mouse to select a peak on projection to
	// energy axis
	if(event == 1) {
		double xd = gPad->AbsPixeltoX(gPad->GetEventX());
        double yd = gPad->AbsPixeltoX(gPad->GetEventY());
        double px = gPad->PadtoX(xd);
        double py = 0;

		// look before and after the peak for the height                                                                           
        for(double x = px-30;
            x < px+100;
            x += 1) {
            if(h1Sega->GetBinContent(h1Sega->GetXaxis()->FindBin(x)) > py) {
				py = h1Sega->GetBinContent(h1Sega->GetXaxis()->FindBin(x));
				px = x;
            }
        }
		py *= 1.01;
		// if(marker) delete marker; 

		// check number of selected candidates
		if(numCandid < 5) {
			marker = new TPolyMarker(1, &px, &py);
			marker->SetMarkerStyle(20);
			marker->SetMarkerColor(kBlue);
			marker->Draw("same");

			candidate[numCandid++] = px; 
		} else {
			printf("CANNOT select more than 5 candidates! \n"); 				  
		}
	}

	// press "u" to undo last selection
	// for peaks
	if(event == 24 && eventX == 117) {
		printf("Undo last selection for fit range...\n");
		if(marker) {
			delete marker;

			candidate[--numCandid] = 0; 			
		}
	}

	// press "d" to display selected candidate
	if(event == 24 && eventX == 100) {
		for(int i = 0; i < 5; i++) {
			printf("Peak No.%d: %.1lf ch, assumed as %.1lf keV\n",
				   i,
				   candidate[i], refPeak[i]); 
		}
	}

	// double click to set upper and lower
	// limit of fit range
	if(event == 61) {
		// left blank
	}

	
	// press "f" to fit selected peak
	if(event == 24 && numCandid < (NUMPEAKS+1)
	   && (eventX == 103 /* f=102 */ || eventX == 103 /* g */)) {

		printf("\n===== Now performing fitting =====\n");

		// loop over selected candidates
		for(int i = 0; i < NUMPEAKS; i++) {
			double sigma = candidate[i]*0.45/100/2.35; 
			fPeak[i] = new TF1(Form("fPeak%d", i), 
							   "gaus(0)+pol1(3)",
							   candidate[i]-8, candidate[i]+8); 
			fPeak[i]->SetParameter(0, 100);
			fPeak[i]->SetParLimits(0, 1e1,
								   h1Sega->GetBinContent(h1Sega->GetXaxis()->FindBin(candidate[i]))*1.2);
			fPeak[i]->SetParameter(1, candidate[i]); 
			fPeak[i]->SetParLimits(1, candidate[i]-1*sigma, candidate[i]+1*sigma);
			fPeak[i]->SetParameter(2, 0.7);
			fPeak[i]->SetParLimits(2, 0.5, 3.0); 
			//
			h1Sega->Fit(Form("fPeak%d",i), "RQB0L");
			fPeak[i]->SetLineColor(kBlue);
			fPeak[i]->Draw("same");
			// get reslution
			resolution[i] = fPeak[i]->GetParameter(2)*2.35/fPeak[i]->GetParameter(1)*100; 
			
			fitX[i] = fPeak[i]->GetParameter(1); 
		}
	}

	// press "c" to perform linear calibration
	// based on fit result
	if(event == 24 && eventX == 99) {
		if(fPeak[NUMPEAKS-2]->GetParameter(1) > 0) {
			fLinear = new TF1("fLinear", "pol1", 0, 3000);
			fLinear->SetParameter(0, 0);
			fLinear->SetParameter(1, 0);
			c->cd();

			pRegression = new TPad("pRegression", "",
								   0.5, 0.0, 0.75, 1.0);
			pRegression->Draw();
			pRegression->cd();
			// pRegression->SetLeftMargin(0.15);
				
			grRegression = new TGraph(//NUMPEAKS,
									  numCandid, 
									  fitX, refPeak);
			grRegression->SetMarkerStyle(21);
			grRegression->SetTitle("Linear Calibration;Energy [arb. u.];Energy [keV]");
			grRegression->Draw("AP");

			grRegression->Fit("fLinear", "RBL0");
			fLinear->SetLineColor(kRed);
			fLinear->Draw("same");

			// plot resolution
			c->cd();
			pResolution = new TPad("pResolution", "", 
								   0.75, 0.0, 1.0, 1.0);
			pResolution->Draw();
			pResolution->cd();
			pResolution->SetLeftMargin(0.15);

			grResolution = new TGraph(//NUMPEAKS,
									  numCandid, 
									  fitX, resolution); 
			grResolution->SetMarkerStyle(21);
			grResolution->SetTitle("Energy Resolution;Energy [arb. u.];Resolution [%]"); 
			grResolution->Draw("AP");

			
		} else {
			printf("Fit candidates first! \n"); 
		}
	}

	
	// press "s" to make time projection gating on fit peak
	// and then fit the halflife
	// if(event == 24 && eventX == 115
	//    && fLinear->GetParameter(0) != 0) {
	// 	printf("Now saving calibration parameters for chan. #%d...\n", chanNum);
	// 	slope[chanNum] = fLinear->GetParameter(1)*0.1;
	// 	intercept[chanNum] = fLinear->GetParameter(0); 
	// 	// slope.push_back(fLinear->GetParameter(1)*0.1);
	// 	// intercept.push_back(fLinear->GetParameter(0));
	// 	// fLinear = new TF1();

	// 	printf("Reviewing saved parameters...\n");
	// 	for(int i = 0; i <= chanNum; i++) {
	// 		printf("SeGA #%d: slope = %.7lf, intercept = %.7lf\n",
	// 			   i, slope[i], intercept[i]); 
	// 	}
	// };


	// if number of channels reaches 17, automatically generate
	// a textfile
	// press "s" to output calibration parameters
	if(event == 24 && eventX == 115) {
		// slope
		fstream outfile;
		outfile.open(((runNum<1000)?Form("./SeGAInit_0%d.txt.slope", runNum):Form("./SeGAInit_%d.txt.slope", runNum)), 
					  iostream::out | iostream::app);
		if(chanNum < 2) {
			outfile << "#bdecayv.sega.slope" << endl
					<< "#" << endl;
		}
		if(chanNum < 10) {
			outfile << "0" << chanNum << "  "
					 << fLinear->GetParameter(1)*0.1 << endl;
		} else {
			outfile << chanNum << "  "
					 << fLinear->GetParameter(1)*0.1 << endl;
		}
		outfile.close();
		// intercept
		outfile.open(((runNum<1000)?Form("./SeGAInit_0%d.txt.intercept", runNum):Form("./SeGAInit_%d.txt.intercept", runNum)), 
					 iostream::out | iostream::app);
		if(chanNum < 2) {
			outfile << "#bdecayv.sega.intercept" << endl
					<< "#" << endl;
		}
		if(chanNum < 10) {
			outfile << "0" << chanNum << "  "
					 << fLinear->GetParameter(0) << endl;
		} else {
			outfile << chanNum << "  "
					 << fLinear->GetParameter(0) << endl;
		}
		outfile.close();

		printf("Calibration parameters for SeGA #%d has been saved!\n",
			   chanNum); 
	}
	
}



#endif
