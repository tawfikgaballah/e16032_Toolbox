// Author: Yongchi Xiao
// Date: 04/01/2020
// Gamma Gamma Analyzer with GUI (GGAG)

// UPDATED with ROOT 6.20

// error of integration under the decay curve (5x halflife)
// 32Na: 16897.2 / 380.1; 
// 33Na: 7508.7 / 241.2;
// 31Na: 19965.0 / 779.8;
//-------------------------------------------
// 32Na: (885.1 keV) 9074.9 / 674.5
// 33Na: (885.1 keV) 1435.7 / 245.6
// 31Na: (171.1 keV) 3273.2 / 743.6
const double ref1500ms[][4] = {19965.0, 779.8, 3241.1, 598.4, // 31Na - 2243 keV
							   16897.2, 380.1, 11484.9, 746.8, // 32Na - 885 keV
							   7508.7, 241.2, 2558.9, 340.6}; // 33Na - 885 keV
							   

#include <TError.h>

#include <TQObject.h>
#include <TGProgressBar.h>
#include <TGFrame.h>
#include <TGMenu.h>
#include <TGNumberEntry.h>
#include <TGStatusBar.h>
#include <RQ_OBJECT.h>
#include <vector>
#include <TGColorSelect.h>
#include <TColor.h>
#include <TApplication.h>
#include <TGClient.h>
#include <TCanvas.h>
#include <TF1.h>
#include <TGButton.h>
#include <TGApplication.h>
#include <TApplication.h>
#include <TGClient.h>
#include <TGFrame.h>
#include <TGMenu.h>
#include <TRootEmbeddedCanvas.h>
#include <TGLabel.h>
#include <TGFileDialog.h>
#include <TFile.h>
#include "TTree.h"
#include "TH1D.h"
#include "TStyle.h"
#include "math.h"
#include <fstream>
#include <iostream>
#include "TROOT.h"
#include "TPaveText.h"

#ifndef ROOT_TGDockableFrame
#include "TGDockableFrame.h"
#endif
#ifndef ROOT_TGDoubleSlider
#include "TGDoubleSlider.h"
#endif
#ifndef ROOT_TGMdiDecorFrame
#include "TGMdiDecorFrame.h"
#endif
#ifndef ROOT_TG3DLine
#include "TG3DLine.h"
#endif
#ifndef ROOT_TGMdiFrame
#include "TGMdiFrame.h"
#endif
#ifndef ROOT_TGMdiMainFrame
#include "TGMdiMainFrame.h"
#endif
#ifndef ROOT_TGMdiMenu
#include "TGMdiMenu.h"
#endif
#ifndef ROOT_TGColorSelect
#include "TGColorSelect.h"
#endif
#ifndef ROOT_TGListBox
#include "TGListBox.h"
#endif
#ifndef ROOT_TGNumberEntry
#include "TGNumberEntry.h"
#endif
#ifndef ROOT_TGScrollBar
#include "TGScrollBar.h"
#endif
#ifndef ROOT_TGComboBox
#include "TGComboBox.h"
#endif
#ifndef ROOT_TGuiBldHintsEditor
#include "TGuiBldHintsEditor.h"
#endif
#ifndef ROOT_TGuiBldNameFrame
#include "TGuiBldNameFrame.h"
#endif
#ifndef ROOT_TGFrame
#include "TGFrame.h"
#endif
#ifndef ROOT_TGMenu
#include "TGMenu.h"
#endif
#ifndef ROOT_TGFileDialog
#include "TGFileDialog.h"
#endif
#ifndef ROOT_TGShutter
#include "TGShutter.h"
#endif
#ifndef ROOT_TGButtonGroup
#include "TGButtonGroup.h"
#endif
#ifndef ROOT_TGCanvas
#include "TGCanvas.h"
#endif
#ifndef ROOT_TGFSContainer
#include "TGFSContainer.h"
#endif
#ifndef ROOT_TGuiBldEditor
#include "TGuiBldEditor.h"
#endif
#ifndef ROOT_TGButton
#include "TGButton.h"
#endif
#ifndef ROOT_TRootContextMenu
#include "TRootContextMenu.h"
#endif
#ifndef ROOT_TGSlider
#include "TGSlider.h"
#endif
#ifndef ROOT_TGFSComboBox
#include "TGFSComboBox.h"
#endif
#ifndef ROOT_TGLabel
#include "TGLabel.h"
#endif
#ifndef ROOT_TGMsgBox
#include "TGMsgBox.h"
#endif
#ifndef ROOT_TRootGuiBuilder
#include "TRootGuiBuilder.h"
#endif
#ifndef ROOT_TGTab
#include "TGTab.h"
#endif
#ifndef ROOT_TGListView
#include "TGListView.h"
#endif
#ifndef ROOT_TGSplitter
#include "TGSplitter.h"
#endif
#ifndef ROOT_TGStatusBar
#include "TGStatusBar.h"
#endif
#ifndef ROOT_TGListTree
#include "TGListTree.h"
#endif
#ifndef ROOT_TGuiBldGeometryFrame
#include "TGuiBldGeometryFrame.h"
#endif
#ifndef ROOT_TGToolTip
#include "TGToolTip.h"
#endif
#ifndef ROOT_TGToolBar
#include "TGToolBar.h"
#endif
#ifndef ROOT_TRootEmbeddedCanvas
#include "TRootEmbeddedCanvas.h"
#endif
#ifndef ROOT_TCanvas
#include "TCanvas.h"
#endif
#ifndef ROOT_TGuiBldDragManager
#include "TGuiBldDragManager.h"
#endif
#ifndef ROOT_TGInputDialog
#include "TGInputDialog.h"
#endif

#include "Riostream.h"

#define PI 3.1415926

#define BINNUM 230

namespace efficiencytools {
	double par14039[7] = {-196.0154575, 383.9575499, -312.9024203,
						  135.3245904, -32.8120350, 4.2325952,
						  -0.2272838
	};
	double par14057[7] = {-11.50983194, -7.70484349, 31.55816037,
						  -25.1129315, 8.88693213, -1.49857809,
						  0.09806254
	};
	double par16032[7] = {
		// -1.15159e+01, -7.70589e+00, 3.15581e+01,
		// -2.51128e+01, 8.88700e+00, -1.49855e+00,
		// 9.80767e-02
		
		// 2nd iteration
		// -34.8085, 10.9720, 29.7664,
        // -26.5415, 8.9171, -1.3544,
        // 0.0768

		// 3rd iteration
		-37.0368, 13.0829, 29.3518,
		-26.6339, 8.93422, -1.34816,
		0.0757452
	}; 

	// functions
	double SegaEfficiency(double *x, double *par);
	double SegaEfficiencyScale(double *x, double *par);
}

namespace generaltools {
	double GetPeakArea(const TF1 *f);
	double GetPeakAreaError(const TF1 *f);
}

double efficiencytools::SegaEfficiency(double *x, double *par) {
	double eff = 0;

	double xx = log(x[0])/log(10.);
	double power = 0;
	for(int i = 0; i < 7; i++) {
		power += pow(xx, i)*par[i]; 
	}

	eff = 100*pow(10, power); 

	return eff; 	
}

double efficiencytools::SegaEfficiencyScale(double *x, double *par) {
	double eff = 0;

	double xx = log(x[0])/log(10.);
	double power = 0;
	for(int i = 0; i < 7; i++) {
		power += pow(xx, i)*par[i]; 
	}

	eff = pow(10, power); 
	eff *= par[7]; 
	
	return eff; 	
}

double generaltools::GetPeakArea(const TF1 *f) {
	double area = f->GetParameter(0)*f->GetParameter(2)*sqrt(2*PI);
    return area;
}

double generaltools::GetPeakAreaError(const TF1 *f) {
    double area  = f->GetParameter(0)*f->GetParameter(2)*sqrt(2*PI);
    double error = area*sqrt(pow(f->GetParError(0)/f->GetParameter(0), 2)
                             +pow(f->GetParError(1)/f->GetParameter(1), 2));
    return error;
}

using namespace std;

double PeakHalflife(double *, double *);
TH1D *h1Background = new TH1D(); 

class MyMainFrame {
private:
	RQ_OBJECT("MyMainFrame");
	TGMainFrame *fMainFrame2741;
	TGCompositeFrame *fMainFrame1332;
	ULong_t ucolor;
	// Boxes
	TGComboBox *fComboBoxMatrixName;
	// embedded canvas
	TRootEmbeddedCanvas *fRootEmbeddedCanvasProjection;
	Int_t wfRootEmbeddedCanvasProjection;
	TCanvas *c132;
	TRootEmbeddedCanvas *fRootEmbeddedCanvasNet;
	Int_t wfRootEmbeddedCanvasNet;
	TCanvas *c133;
	TRootEmbeddedCanvas *fRootEmbeddedCanvasOverlap;
	Int_t wfRootEmbeddedCanvasOverlap;
	TCanvas *c134;
	TRootEmbeddedCanvas *fRootEmbeddedCanvasCurve;
	Int_t wfRootEmbeddedCanvasCurve;
	TCanvas *c135;
	// status bar
	TGStatusBar *fStatusBarFit;
	TGStatusBar *fStatusBarCoinc;
	TGStatusBar *fStatusBarArea;
	// double sliders
	TGDoubleHSlider *sliderZoom;
	TGDoubleHSlider *sliderZoomCoinc;
	// TGTextButton *fTextButtonZoom;
	TGLabel *fLabelZoom; 
	TGDoubleHSlider *sliderFitRange;
	TGLabel *fLabelFitRange; 
	TGHSlider *sliderCent;
	TGLabel *fLabelCent; 
	TGNumberEntry *rebinProjection;
	TGNumberEntry *rebinTime;
	TGHSlider *sliderSubtract;
	TGHSlider *sliderCoinc;
	// number entries
	TGNumberEntry *setSigma;
	// other buttons
	TGTextButton *fTextButtonFit;
	TGTextButton *fTextButtonAnchor;
	TGTextEntry *fTextEntryDecayNumber; 
	TGTextEntry *fTextEntryDecayNumberError; 
	TGTextEntry *fTextEntryGammaNumber; 
	TGTextEntry *fTextEntryGammaNumberError; 
	TGTextButton *fTextButtonProject;
	TGTextButton *fTextButtonSaveEnergy;
	TGTextButton *fTextButtonGate;
	TGTextButton *fTextButtonInput; 
	TGTextButton *fTextButtonSave;
	TGTextButton *fTextButtonExit;
	// labels
	TGLabel *fLabelRebin;
	TGLabel *fLabelRebinTime;
	TGLabel *fLabelSigma;
	TGLabel *fLabelStatusBarCoinc;
	TGLabel *fLabelArea; 
	// text input
	TGTextEntry *fTextEntryHistoName; //fTextEntryMatrix;
	TGTextEntry *fTextEntryRootName; 
	// entry of half-life
	TGTextEntry *fTextEntryHalflife; 
	TGLabel *fLabelHalflife; 
	TGNumberEntry *halflifeTimes;

	// fit the half-life
	// by gating on a peak @TEMP
	TGTextEntry *fTextEntryExpectedHalflife; 
	TGLabel *fLabelExpectedHalflife; 
	TGTextButton *fTextButtonHalflife;
	TGStatusBar *fStatusBarHalflife;
	TGLabel *fLabelFitHalflife; 
	TGTextButton *fTextButtonRecord;
	TGTextEntry *fTextEntryPeakRecorder; 


	
	// spectroscopy stuff
private:
	TFile *myroot;
	unsigned int NUCLEUSMASS; 
	TH2D *h2Matrix; // the original read in 2-d histogram
	double edges[BINNUM+1]; 
	double halflife; 
	TH1D *h1ProjectionX; // the projection of the 2-d histogram
	TH1D *CiteProjectionHisto(); // redo the projeciton	
	TH1D *h1Gate; // contents gated on the fit peak
	TH1D *CiteGateHisto(); 
	TH1D *h1Bkg; // contents as background
	TH1D *CiteBackgroundHisto();
	TH1D *h1Sub; // contents as (gate - background)
	TH1D *CiteSubtractionHisto();
	TLine *fitLow;
	TLine *fitHigh; 
	TPolyMarker *peakMarker; 
	TPolyMarker *peakMarker2;  // for picking coincident peak
	TF1 *fPeak;
	TLine *gateLow;
	TLine *gateHigh;
	TLine *bkgLow;
	TLine *bkgHigh;
	TF1 *f1Efficiency; 
	TF1 *f1EfficiencyScale;
	TH2D *h2MatrixOut;
	TFile *outroot; 
	TF1 *f1BellTotal;

	// for calculation of abs. intensities
	// of gamma-rays
	double refDecayNumber;
	double refDecayNumberError;
	double refGammaNumber;
	double refGammaNumberError;
	double anchorGammaNumber;
	double anchorGammaNumberError;
	double gammaNumber;
	double gammaNumberError;
	fstream outfile; 
	
public:
	MyMainFrame(TFile *, unsigned int);
	virtual ~MyMainFrame();

public: // some basic tools
	TH1D* GateAndProject(const TH2D*,
						 const char*,
						 bool,
						 double, double);
	TH1D* SubtractTH1D(TH1D*,
					   TH1D*,
					   const char*);
	// const int); 
public: // functions as signals
	void SelectMatrix(); 

	
public:	// functions as slots
	void LoadAndProject(Int_t);
	// void DoTakeHalflife(); 
	void DoMultiplyHalflife(Long_t);
	void DoRebinProjection(Long_t);
	// void DoProjection(Long_t); 
	void DoProjection(); 
	void DoProject(); 
	void DoZoom();
	void DoZoomFitRange(); 
	void DoSelectPeak(Int_t);
	void DoSelectCoincPeak(Int_t);
	void DoFit();
	void DoPlaceAnchor();
	void DoGate();
	void DoZoomCoinc();
	void DoMoveBackground();
	void DoInput();
	void DoSaveProjection();
	void DoHalflife();
	void DoRecordPeak();
};

MyMainFrame::~MyMainFrame() {
	fMainFrame2741->Cleanup();
	delete fMainFrame2741; 
}

// spectroscopic tools
TH1D* MyMainFrame::CiteProjectionHisto() {	
	TH1D *h1_ = new TH1D(); 
	h1_->Add(h1ProjectionX); 
	h1_->GetXaxis()->SetNdivisions(108);
	h1_->GetXaxis()->SetLabelSize(0.065);
	h1_->GetYaxis()->SetNdivisions(108);
	h1_->GetYaxis()->SetLabelSize(0.065);

	return h1_; 
}

TH1D* MyMainFrame::CiteGateHisto() {
	TH1D *h1_ = new TH1D("", "",
						 BINNUM, edges);
	h1_->Add(h1Gate); // already made
	h1_->SetLineColor(kRed);
	h1_->GetXaxis()->SetNdivisions(108);
	h1_->GetXaxis()->SetLabelSize(0.065);
	h1_->GetYaxis()->SetNdivisions(108);
	h1_->GetYaxis()->SetLabelSize(0.065);

	return h1_;
}

TH1D* MyMainFrame::CiteBackgroundHisto() {
	TH1D *h1_ = new TH1D("", "",
						 BINNUM, edges);
	h1_->Add(h1Bkg); // already made
	h1_->SetLineColor(kBlue);
	h1_->GetXaxis()->SetNdivisions(108);
	h1_->GetXaxis()->SetLabelSize(0.065);
	h1_->GetYaxis()->SetNdivisions(108);
	h1_->GetYaxis()->SetLabelSize(0.065);

	h1Background = h1_; 
	return h1_;
}


TH1D* MyMainFrame::CiteSubtractionHisto() {
	TH1D *h1_ = new TH1D("", "",
						 BINNUM, edges);
	h1_->Add(h1Sub); // already made
	h1_->SetLineColor(kBlack);
	h1_->GetXaxis()->SetNdivisions(108);
	h1_->GetXaxis()->SetLabelSize(0.065);
	h1_->GetYaxis()->SetNdivisions(108);
	h1_->GetYaxis()->SetLabelSize(0.065);

	return h1_; 
}


// some basic tools
TH1D* MyMainFrame::GateAndProject(const TH2D* h2,
								  const char* hName = "hpx_",
								  bool toX = true,
								  double ll = 0,
								  double ul = 3000) {
    TH1D *h1Temp = new TH1D("", "",
							BINNUM, edges);
	
    if(toX == true) { // projection to X    
		h1Temp = h2->ProjectionX("hX", h2->GetYaxis()->FindBin(ll), h2->GetYaxis()->FindBin(ul));
    } else { // projection to Y
		h1Temp = h2->ProjectionY("hY", h2->GetXaxis()->FindBin(ll), h2->GetXaxis()->FindBin(ul));
    }
    h1Temp->SetName(hName);

    return h1Temp;
}

TH1D* MyMainFrame::SubtractTH1D(TH1D *hTotal, TH1D *hBkg,
								const char* hName = "hSub_") {
    TH1D *hTemp_ = new TH1D("", "",
							BINNUM, edges);

	TH1D *hTotal_ = new TH1D("", "",
							 BINNUM, edges);
	hTotal_->Add(hTotal);
	TH1D *hBkg_ = new TH1D("", "",
						   BINNUM, edges);
	hBkg_->Add(hBkg); 

    hTemp_->Add(hTotal);
    hTemp_->Add(hBkg, -1);
    hTemp_->SetName(hName);
	
    return hTemp_;
}

// FUNCTIONS AS SLOTS
void MyMainFrame::LoadAndProject(Int_t t) {
	stringstream stringValue;
	stringValue << fTextEntryHalflife->GetText();

	halflife = 0;
	stringValue >> halflife;

	halflife *= halflifeTimes->GetNumber(); // in ms
	halflife /= 1000.0; // in seconds

	
	// get 2-D matrix
	TH2D *h2Matrix_ = new TH2D(//"h2Matrix_", "",
							   "", "", 
							   4500, 0, 4500, 
							   BINNUM, edges);
	myroot->GetObject(myroot->GetListOfKeys()->At(t)->GetName(), h2Matrix_);
	// h2Matrix = new TH2D(); 
	h2Matrix = (h2Matrix_);
	h2Matrix->GetXaxis()->SetRangeUser(0, 3600);
	h2Matrix->GetYaxis()->SetRangeUser(0, 3600);
	
	
	// make projection to x
	h1ProjectionX = GateAndProject(h2Matrix,
								   "h1ProjectionX",
								   true,
								   0, halflife); 

	// plot
	fRootEmbeddedCanvasProjection->GetCanvas()->cd();
	TH1D *h1_ = new TH1D();
	h1_ = CiteProjectionHisto();
	h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
	h1_->Draw("hist");
	fRootEmbeddedCanvasProjection->GetCanvas()->Update();	
}

void MyMainFrame::DoProjection() {
	stringstream stringValue;
	stringValue << fTextEntryHalflife->GetText();

	halflife = 0;
	stringValue >> halflife;

	halflife *= halflifeTimes->GetNumber(); // in ms
	fTextEntryPeakRecorder->SetText(Form("peaks_finder_x%.1lfms", halflife));

	halflife /= 1000.0; 

	
	
	// redo projection
	h1ProjectionX = new TH1D();
	h1ProjectionX = GateAndProject(h2Matrix,
								   "h1ProjectionX",
								   true,
								   // reset projection range accordingly
								   0,
								   halflife); 

	TH1D *h1_ = new TH1D();
	h1_ = CiteProjectionHisto();
	h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition()); // zoom
		
	// replot
	fRootEmbeddedCanvasProjection->GetCanvas()->cd();
	h1_->Draw("hist");
	fRootEmbeddedCanvasProjection->GetCanvas()->Update();	
}

void MyMainFrame::DoZoom() {
	if((bool)h1ProjectionX) {
		fRootEmbeddedCanvasProjection->GetCanvas()->cd();
		TH1D *h1_ = new TH1D();
		h1_ = CiteProjectionHisto();
		h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
		h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
									  sliderZoom->GetMaxPosition()); // zoom
		h1_->Draw("hist");
		fRootEmbeddedCanvasProjection->GetCanvas()->Update();

		// adjust zoomer for fit range accordingly
		sliderFitRange->SetRange(sliderZoom->GetMinPosition(),
								 sliderZoom->GetMaxPosition());
		sliderFitRange->SetPosition((sliderZoom->GetMinPosition()+sliderZoom->GetMaxPosition())/2.0-50,
									(sliderZoom->GetMinPosition()+sliderZoom->GetMaxPosition())/2.0+50);
		fitLow = new TLine(sliderFitRange->GetMinPosition(), h1_->GetMinimum(),
						   sliderFitRange->GetMinPosition(), h1_->GetMaximum());
		fitHigh = new TLine(sliderFitRange->GetMaxPosition(), h1_->GetMinimum(),
							sliderFitRange->GetMaxPosition(), h1_->GetMaximum());
		fitLow->SetLineColor(kBlack);
		fitHigh->SetLineColor(kBlack);
		
	}
}

void MyMainFrame::DoZoomFitRange() {
	TH1D *h1_ = new TH1D();
	h1_ = CiteProjectionHisto(); 
	h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition()); // zoom
	
	fitLow = new TLine(sliderFitRange->GetMinPosition(), h1_->GetMinimum(),
					   sliderFitRange->GetMinPosition(), h1_->GetMaximum());
	fitHigh = new TLine(sliderFitRange->GetMaxPosition(), h1_->GetMinimum(),
						sliderFitRange->GetMaxPosition(), h1_->GetMaximum());
	fitLow->SetLineColor(kBlack);
	fitHigh->SetLineColor(kBlack);

	// refresh and plot
	fRootEmbeddedCanvasProjection->GetCanvas()->cd();
	h1_->Draw("hist");
	fitLow->Draw("same");
	fitHigh->Draw("same");
	fRootEmbeddedCanvasProjection->GetCanvas()->Update();

	
}


void MyMainFrame::DoSelectPeak(Int_t) {
	// adjust range based on zoomed in/out range
	sliderCent->SetRange(sliderZoom->GetMinPosition(),
						 sliderZoom->GetMaxPosition());
		
	// get the histogram
	TH1D *h1_ = new TH1D();
	h1_ = CiteProjectionHisto(); 
	h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition()); // zoom
	double px = sliderCent->GetPosition();
	double py = h1_->GetBinContent(h1_->GetXaxis()->FindBin(sliderCent->GetPosition())); 
	py *= 1.02; 

	peakMarker = new TPolyMarker(1, &px, &py);
	peakMarker->SetMarkerStyle(20);
	peakMarker->SetMarkerColor(2);

	// refresh and plot
	fRootEmbeddedCanvasProjection->GetCanvas()->cd();
	h1_->Draw("hist");	
	peakMarker->Draw("same");
	fRootEmbeddedCanvasProjection->GetCanvas()->Update();
}




void MyMainFrame::DoFit() {
	TH1D *h1_ = new TH1D();
	h1_ = CiteProjectionHisto(); 
	h1_->Rebin((int)rebinProjection->GetNumber()); // remember to rebin
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition()); // zoom

	fPeak = new TF1("fPeak", "gaus(0)+pol1(3)",
					sliderFitRange->GetMinPosition(),
					sliderFitRange->GetMaxPosition()); 
	// preparation before fitting
	fPeak->SetParameter(0, h1_->GetBinContent(h1_->GetXaxis()->FindBin(sliderCent->GetPosition())));
	fPeak->SetParLimits(0, 0,
						1.5*h1_->GetBinContent(h1_->GetXaxis()->FindBin(sliderCent->GetPosition()))); 
	fPeak->SetParameter(1, sliderCent->GetPosition());
	fPeak->SetParLimits(1,
						sliderCent->GetPosition()-1.5,
						sliderCent->GetPosition()+1.5);
	fPeak->SetParameter(2, 1.2);
	fPeak->SetParLimits(2, 0.5, sliderCent->GetPosition()*0.5/100/2.35*2);
	// fit and plot
	h1_->Fit("fPeak", "RB0QL");
	fRootEmbeddedCanvasProjection->GetCanvas()->cd();
	h1_->Draw("hist");
	fPeak->Draw("same");
	fRootEmbeddedCanvasProjection->GetCanvas()->Update();

	// plot scaled efficiency curve
	f1EfficiencyScale->SetParameter(7, generaltools::GetPeakArea(fPeak));
	fRootEmbeddedCanvasCurve->GetCanvas()->cd();
	fRootEmbeddedCanvasCurve->GetCanvas()->Update();

	// update the fit status bar to show centroid
	fStatusBarFit->AddText(Form("%.1lf(%.1lf)",
								fPeak->GetParameter(1),
								fPeak->GetParameter(2)));
	fStatusBarArea->AddText(Form("%.1lf(%.1lf)",
								 generaltools::GetPeakArea(fPeak)/f1Efficiency->Eval(fPeak->GetParameter(1))*100.0/rebinProjection->GetNumber(),
								 generaltools::GetPeakAreaError(fPeak)/f1Efficiency->Eval(fPeak->GetParameter(1))*100.0/rebinProjection->GetNumber())); 
}

// select a gamma peak as an anchor
// in e16032:
// for 32Na, it should be 885 keV
void MyMainFrame::DoPlaceAnchor() {
	anchorGammaNumber = generaltools::GetPeakArea(fPeak)/f1Efficiency->Eval(fPeak->GetParameter(1))*100;
	anchorGammaNumberError = generaltools::GetPeakAreaError(fPeak)/f1Efficiency->Eval(fPeak->GetParameter(1))*100;
	// verbose
	printf("%.1lf keV was selected as the anchor \n",
		   fPeak->GetParameter(1)); 
}

// Now deal with spectrum on the time domain

void MyMainFrame::DoGate() {
	sliderSubtract->SetPosition(0);
	
	if((bool)fPeak && fPeak->GetParameter(1) > 0) {
		gateLow = new TLine(fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->Eval(fPeak->GetParameter(1) - 8*fPeak->GetParameter(2))*0.5,
							fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->Eval(fPeak->GetParameter(1))*1.1);
	 	gateHigh = new TLine(fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							 fPeak->Eval(fPeak->GetParameter(1) + 8*fPeak->GetParameter(2))*0.5,
							 fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							 fPeak->Eval(fPeak->GetParameter(1))*1.1);
		bkgLow = new TLine(fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
						   fPeak->Eval(fPeak->GetParameter(1) - 8*fPeak->GetParameter(2))*0.5,
						   fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
						   fPeak->Eval(fPeak->GetParameter(1))*1.1);
		bkgHigh = new TLine(fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->Eval(fPeak->GetParameter(1) - 8*fPeak->GetParameter(2))*0.5,
							fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->Eval(fPeak->GetParameter(1))*1.1);

		gateLow->SetLineColor(kRed);
		gateHigh->SetLineColor(kRed);
		bkgLow->SetLineColor(kBlue+4);
		bkgHigh->SetLineColor(kBlue+4);

		TH1D *h1_ = new TH1D();
		h1_ = CiteProjectionHisto();
		h1_->Rebin((int)rebinProjection->GetNumber()); 
		h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
									  sliderZoom->GetMaxPosition());

		// refresh and plot
		// on projection canvas
		fRootEmbeddedCanvasProjection->GetCanvas()->cd();
		h1_->Draw("hist");
		gateLow->Draw("same");
		gateHigh->Draw("same");
		bkgLow->Draw("same");
		bkgHigh->Draw("same");
		fPeak->Draw("same");
		fRootEmbeddedCanvasProjection->GetCanvas()->Update();

		// make subtraction
		// h1Gate = new TH1D();
		h1Gate = GateAndProject(h2Matrix,
								"h1Gate",
								false, // project to y-axis
								fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
								fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
		// h1Bkg = new TH1D();
		h1Bkg = GateAndProject(h2Matrix,
							   "h1Bkg",
							   false, // project to y-axis
							   fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
							   fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
		// h1Sub = new TH1D();
		h1Sub = SubtractTH1D(h1Gate, h1Bkg, "h1Sub"); 

		TH1D* h1Gate_ = CiteGateHisto(); 
		TH1D* h1Bkg_ = CiteBackgroundHisto();
		TH1D *h1Sub_ = CiteSubtractionHisto();
	
		// refresh and plot
		// on gated and background canvas (with overlapping)
		fRootEmbeddedCanvasOverlap->GetCanvas()->cd();
		h1Gate_->Draw("hist");
		h1Bkg_->Draw("samehist");
		fRootEmbeddedCanvasOverlap->GetCanvas()->Update();
		
		// put subtracted into another canvas
		fRootEmbeddedCanvasNet->GetCanvas()->cd();
		h1Sub_->Draw("hist");
		fRootEmbeddedCanvasNet->GetCanvas()->Update(); 

		// on the curve canvas
		TH1D *h1Sub__ = CiteSubtractionHisto();
		h1Sub__->SetMinimum(0);
		fRootEmbeddedCanvasCurve->GetCanvas()->cd();
		fRootEmbeddedCanvasCurve->GetCanvas()->Clear();
		// h1Sub__->Draw("hist");
		h1Gate_->Draw("hist");
		fRootEmbeddedCanvasCurve->GetCanvas()->Update(); 
	}
}

void MyMainFrame::DoMoveBackground() {
	// the background moves
	bkgLow = new TLine(sliderSubtract->GetPosition() + fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
					   fPeak->Eval(fPeak->GetParameter(1) - 8*fPeak->GetParameter(2))*0.5,
					   sliderSubtract->GetPosition() + fPeak->GetParameter(1) - 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
					   fPeak->Eval(fPeak->GetParameter(1))*1.1);
	bkgHigh = new TLine(sliderSubtract->GetPosition() + fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
						fPeak->Eval(fPeak->GetParameter(1) - 8*fPeak->GetParameter(2))*0.5,
						sliderSubtract->GetPosition() + fPeak->GetParameter(1) + 0.5*setSigma->GetNumber()*fPeak->GetParameter(2),
						fPeak->Eval(fPeak->GetParameter(1))*1.1);

	TH1D *h1_ = new TH1D();
	h1_ = CiteProjectionHisto();
	h1_->Rebin((int)rebinProjection->GetNumber()); 
	h1_->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								  sliderZoom->GetMaxPosition());

	// plot in projection canvas
	fRootEmbeddedCanvasProjection->GetCanvas()->cd();
	h1_->Draw("hist");
	fPeak->Draw("same");
	bkgLow->SetLineColor(kBlue);
	bkgHigh->SetLineColor(kBlue);
	gateLow->Draw("same");
	gateHigh->Draw("same");
	bkgLow->Draw("same");
	bkgHigh->Draw("same");
	fRootEmbeddedCanvasProjection->GetCanvas()->Update();
		
	// redo the subtraction
	h1Gate = GateAndProject(h2Matrix,
							"h1Gate",
							false, // project to y-axis
							fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
	h1Bkg = GateAndProject(h2Matrix,
						   "h1Bkg",
						   false, // project to y-axis
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
	h1Sub = SubtractTH1D(h1Gate, h1Bkg, "h1Sub"); 
		
	TH1D* h1Gate_ = CiteGateHisto(); 
	TH1D* h1Bkg_ = CiteBackgroundHisto();
	TH1D *h1Sub_ = CiteSubtractionHisto();
		
	// plot in overlap canvas		
	fRootEmbeddedCanvasOverlap->GetCanvas()->cd();
	// h1Gate_->GetXaxis()->SetRangeUser(10, 3600); 
	// h1Bkg_->GetXaxis()->SetRangeUser(10, 3600);
	h1Gate_->Draw("hist");
	h1Bkg_->Draw("samehist"); 
	fRootEmbeddedCanvasOverlap->GetCanvas()->Update();

	// plot in coincidence canvas
	fRootEmbeddedCanvasNet->GetCanvas()->cd();
	h1Sub_->Draw("hist");
	fRootEmbeddedCanvasNet->GetCanvas()->Update();

	// compare to expected curve
	TH1D *h1Sub__ = h1Sub;
	h1Sub__ = CiteSubtractionHisto(); 
	h1Sub__->SetMinimum(0);
	fRootEmbeddedCanvasCurve->GetCanvas()->cd();
	fRootEmbeddedCanvasCurve->GetCanvas()->Clear();
	// f1EfficiencyScale->Draw("");
	// h1Sub__->SetMinimum(1e-3); 
	// h1Sub__->Draw("hist"); // @temp
	h1Gate_->Draw("hist");
	fRootEmbeddedCanvasCurve->GetCanvas()->Update(); 

}

void MyMainFrame::DoZoomCoinc() {
	// redo the subtraction
	// gate
	h1Gate = GateAndProject(h2Matrix,
							"h1Gate",
							false, // project to y-axis
							fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
							fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));	
	// background
	h1Bkg = GateAndProject(h2Matrix,
						   "h1Bkg",
						   false, // project to y-axis
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) - setSigma->GetNumber()*fPeak->GetParameter(2),
						   sliderSubtract->GetPosition() + fPeak->GetParameter(1) + setSigma->GetNumber()*fPeak->GetParameter(2));
	// subtraction
	h1Sub = SubtractTH1D(h1Gate, h1Bkg, "h1Sub"); 
	// (int)rebinProjection->GetNumber()); 
	// // rebin time spectrum
	// h1Gate->Rebin((int)rebinTime->GetNumber()); 
	// h1Bkg->Rebin((int)rebinTime->GetNumber());
	// h1Sub->Rebin((int)rebinTime->GetNumber()); 

	TH1D *h1Sub_ = CiteSubtractionHisto();
		
	// refresh and plot
	// coincidence canvas
	fRootEmbeddedCanvasNet->GetCanvas()->cd();
	h1Sub_->Draw("hist");
	fRootEmbeddedCanvasNet->GetCanvas()->Update();

	// refresh and plot
	// overall canvas
	TH1D *h1Sub__ = CiteSubtractionHisto(); 
	h1Sub__->SetMinimum(0);
}

void MyMainFrame::DoSelectCoincPeak(Int_t) {
	;
}



void MyMainFrame::DoInput() {
	;
}

void MyMainFrame::DoSaveProjection() {
	// get the name of the histogram and root file
	outroot = new TFile(fTextEntryRootName->GetText(), "UPDATE");
	TH1D *h1 = CiteProjectionHisto();
	h1->GetXaxis()->SetRangeUser(sliderZoom->GetMinPosition(),
								 sliderZoom->GetMaxPosition());
	h1->SetName(fTextEntryHistoName->GetText()); 
	h1->Write(fTextEntryHistoName->GetText());
	outroot->Close();

	printf("The projection has been saved! \n");
}

double PeakHalflife(double *x, double *par) {
	// check CiteBackgroundHisto() for the evaluation of the background
	double peak = par[0]*par[1]*x[0]*exp(par[1]*-x[0]);
	double background = par[2]*h1Background->GetBinContent(h1Background->FindBin(x[0]));

	return (peak+background); 
}

void MyMainFrame::DoHalflife() {
	TH1D* h1Gate_ = CiteGateHisto(); 
	TH1D* h1Bkg_ = CiteBackgroundHisto();
	TH1D *h1Sub_ = CiteSubtractionHisto();

	// get expected halflife
	stringstream stringValue;
	stringValue << fTextEntryExpectedHalflife->GetText();

	double halflife = 0;
	stringValue >> halflife;
	halflife /= 1.0e3; // in seconds
	double lambda = 0.693/halflife; // lambda (1/s)

	f1BellTotal = new TF1();
	f1BellTotal = new TF1("f1BellTotal", PeakHalflife, 
						  1e-6, 1e2, 3);
	f1BellTotal->SetParameter(0, 1e2);
	f1BellTotal->SetParLimits(0, 0, 1e8); 
	f1BellTotal->SetParameter(1, lambda);
	f1BellTotal->SetParLimits(1,
							  0.693/(10*halflife),
							  0.693/(halflife/10.0)); 
	f1BellTotal->SetParameter(2, 1); 
	f1BellTotal->SetParLimits(2, 1e-1, 1e1); 
	
	// fit and plot
	fRootEmbeddedCanvasCurve->GetCanvas()->cd();
	// h1Gate_->Draw("hist");
	h1Sub_->SetMinimum(1e-3); 
	h1Gate_->Draw("hist"); 
	// h1Gate_->Fit("f1BellTotal", "RB0ME");
	// f1BellTotal->SetLineColor(kBlue);
	// f1BellTotal->Draw("same");

	h1Gate_->Fit("f1BellTotal", "RB0ME");
	f1BellTotal->Draw("same");
	TF1 *f1Bell = new TF1("f1Bell", "[0]*[1]*x*exp(-1*[1]*x)",
						  1e-7, 1e2);
	// f1Bell->SetParameter(0, 1e2);
	// f1Bell->SetParLimits(0, 0, 1e8); 
	// f1Bell->SetParameter(1, lambda);
	// f1Bell->SetParLimits(1,
	// 						  0.693/(10*halflife),
	// 						  0.693/(halflife/10.0)); 
	// f1Bell->SetParameter(2, 1e2); 
	// f1Bell->SetParLimits(2, 1e-1, 1e1); 
	f1Bell->SetParameter(0, f1BellTotal->GetParameter(0)); 
	f1Bell->SetParameter(1, f1BellTotal->GetParameter(1));
	f1Bell->SetLineColor(kBlack);
	f1Bell->Draw("same"); 
	fRootEmbeddedCanvasCurve->GetCanvas()->Update();

	// update the status bar
	fStatusBarHalflife->AddText(Form("%.1lf(%.1lf)",
									 1000*0.693/f1BellTotal->GetParameter(1),
									 1000*0.693*f1BellTotal->GetParError(1)/pow(f1BellTotal->GetParameter(1), 2))); 
	// fStatusBarHalflife->AddText(Form("%.1lf(%.1lf)",
	// 								 1000*0.693/f1Bell->GetParameter(1),
	// 								 1000*0.693*f1Bell->GetParError(1)/pow(f1Bell->GetParameter(1), 2))); 
}

void MyMainFrame::DoRecordPeak() {
	// all numbers are given in percentate
	double intensity = 0;
	double intensityError = 0;

	intensity = refGammaNumber/refDecayNumber;
	intensity *= (generaltools::GetPeakArea(fPeak)/f1Efficiency->Eval(fPeak->GetParameter(1))*100.0)/anchorGammaNumber;
	intensity *= 100; 

	intensityError = intensity*sqrt(pow(refGammaNumberError/refGammaNumber, 2.0)
									+ pow(refDecayNumberError/refDecayNumber, 2.0)
									+ pow(anchorGammaNumberError/anchorGammaNumber, 2.0)
									+ pow(generaltools::GetPeakAreaError(fPeak)/generaltools::GetPeakArea(fPeak), 2.0)
									);
	// verbose
	printf("The abs. intensity of this gamma transition @ %.1lf(%.1lf) keV is %.1lf(%.1lf) %%\n",
		   fPeak->GetParameter(1), fPeak->GetParameter(2), 
		   intensity, intensityError);

	// output to text file
	outfile.open(//"Transitions_Record.txt",
				 Form("%s.txt", fTextEntryPeakRecorder->GetText()), 
				 std::iostream::out | std::iostream::app);
	outfile << fPeak->GetParameter(1) << "  " << fPeak->GetParameter(2) << "  "
			// << generaltools::GetPeakArea(fPeak) << "  " << generaltools::GetPeakAreaError(fPeak) << "  "
			<< intensity << "  " << intensityError
			<< endl;
	outfile.close();
		
}

MyMainFrame::MyMainFrame(TFile *inroot, unsigned int NUCLEUSMASS_) {
	// constructor function
	myroot = inroot;
	NUCLEUSMASS = NUCLEUSMASS_;
	if(NUCLEUSMASS > 33) NUCLEUSMASS = 33;
	else if(NUCLEUSMASS < 31) NUCLEUSMASS = 31; 

	// initialize efficiency curve
	f1Efficiency = new TF1("f1EfficiencyScale",
						   efficiencytools::SegaEfficiency,
						   0, 3600,
						   7);
	f1EfficiencyScale = new TF1("f1EfficiencyScale",
								efficiencytools::SegaEfficiencyScale,
								0, 3600,
								8);
	for(int i = 0; i < 8; i++) {
		if(i < 7) {
			f1Efficiency->SetParameter(i, efficiencytools::par16032[i]); 
			f1EfficiencyScale->SetParameter(i, efficiencytools::par16032[i]); 
		} else {;}
	}
	

	// initialize some histograms
	int cnt = 0;
	for(int i = -18; i < 6; i++) {
		for(int j = 0; j < 10; j++) {
			edges[cnt] = pow(M_E, (i + 0.1*j));
			cnt++;
			if(cnt > BINNUM) break;
		}
	}

	h2Matrix = new TH2D("", "",
						4500, 0, 4500, 
						BINNUM, edges);
	h1ProjectionX = new TH1D("", "",
							 BINNUM, edges);
	h1Gate = new TH1D("", "",
					  BINNUM, edges); 
	h1Bkg = new TH1D("", "",
					 BINNUM, edges); 
	h1Sub = new TH1D("", "",
					 BINNUM, edges);
	

	// main frame
	fMainFrame2741 = new TGMainFrame(gClient->GetRoot(),
									 10, 10,
									 kMainFrame | kVerticalFrame |
									 kLHintsExpandX | kLHintsExpandY);
	fMainFrame2741->SetName("fMainFrame2741");
	fMainFrame2741->SetLayoutBroken(kTRUE);
	fMainFrame2741->Resize(1000, 800);
	
	// composite frame
	fMainFrame1332 = new TGCompositeFrame(fMainFrame2741,
										  1000, 800, 
										  kVerticalFrame | kLHintsExpandX | kLHintsExpandY );
	fMainFrame1332->SetName("fMainFrame1332");
	fMainFrame1332->SetLayoutBroken(kTRUE);

	gClient->GetColorByName("#ffffff",ucolor);

	// Boxes
	// combo box
	fComboBoxMatrixName = new TGComboBox(fMainFrame1332,-1,kHorizontalFrame | kSunkenFrame | kOwnBackground);
	fComboBoxMatrixName->SetName("fComboBoxMatrixName");

	int total = 0;
	TKey *key;
	TIter next((TList *)inroot->GetListOfKeys());
	while ((bool)(key = (TKey *)next())) {
		TClass *cl = gROOT->GetClass(key->GetClassName());
		if(cl->InheritsFrom("TH2D")) {
			TH2D *h = (TH2D*)key->ReadObj();
			printf("Matrix found: %s \n", h->GetName()); 
			fComboBoxMatrixName->AddEntry(h->GetName(), total++); 
		}
	}
	fComboBoxMatrixName->Resize(88,25);
	fComboBoxMatrixName->Select(-1);
	fMainFrame1332->AddFrame(fComboBoxMatrixName, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fComboBoxMatrixName->MoveResize(8,8,155,25);
	fComboBoxMatrixName->Connect("Selected(Int_t)", "MyMainFrame", this, "LoadAndProject(Int_t)");

	// entry of half-life
	fTextEntryHalflife = new TGTextEntry(fMainFrame1332, "Halflife", -1);   
	fTextEntryHalflife->SetMaxLength(6);
	fTextEntryHalflife->SetAlignment(kTextLeft);
	fTextEntryHalflife->SetText("12.5");
	fTextEntryHalflife->Resize(368,fTextEntryHalflife->GetDefaultHeight());
	fMainFrame1332->AddFrame(fTextEntryHalflife, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryHalflife->MoveResize(8, 38, 50, 25);
	fTextEntryHalflife->Connect("ReturnPressed()", "MyMainFrame", this, "DoProjection()"); 
	// label of this entry
	fLabelHalflife = new TGLabel(fMainFrame1332,"(ms)  x ");
	fLabelHalflife->SetTextJustify(36);
	fLabelHalflife->SetMargins(0,0,0,0);
	fLabelHalflife->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelHalflife, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelHalflife->MoveResize(58,38,50,25);
	// times of half-life
	halflifeTimes = new TGNumberEntry(fMainFrame1332, 0, 4, 990,
									  TGNumberFormat::kNESInteger,
									  TGNumberFormat::kNEANonNegative,
									  TGNumberFormat::kNELLimitMinMax,
									  1, 10); 
	halflifeTimes->SetName("halflifeTimes");
	halflifeTimes->SetIntNumber(1); 
	fMainFrame1332->AddFrame(halflifeTimes, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	halflifeTimes->MoveResize(110,38,45,25);
	halflifeTimes->Connect("ValueSet(Long_t)", "MyMainFrame", this, "DoProjection()"); 

	// [Save Energy Spectrum]
	fTextButtonSaveEnergy = new TGTextButton(fMainFrame1332,"Save Proj.",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonSaveEnergy->SetTextJustify(36);
	fTextButtonSaveEnergy->SetMargins(0,0,0,0);
	fTextButtonSaveEnergy->SetWrapLength(-1);
	fTextButtonSaveEnergy->Resize(88,25);
	fMainFrame1332->AddFrame(fTextButtonSaveEnergy, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonSaveEnergy->MoveResize(8, 160, 100, 25);
	fTextButtonSaveEnergy->Connect("Clicked()", "MyMainFrame", this, "DoSaveProjection()"); 
	// Histogram Name of The Energy Spectrum
	fTextEntryHistoName = new TGTextEntry(fMainFrame1332, "Halflife", -1);   
	fTextEntryHistoName->SetMaxLength(30);
	fTextEntryHistoName->SetAlignment(kTextLeft);
	fTextEntryHistoName->SetText("h1Proj_N_x_cond");
	fTextEntryHistoName->Resize(368,fTextEntryHistoName->GetDefaultHeight());
	fMainFrame1332->AddFrame(fTextEntryHistoName, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryHistoName->MoveResize(8, 100, 155, 25);
	// fTextEntryHistoName->Connect("ReturnPressed()", "MyMainFrame", this, "DoProjection()"); 
	// Name of the output root file
	fTextEntryRootName = new TGTextEntry(fMainFrame1332, "Halflife", -1);   
	fTextEntryRootName->SetMaxLength(30);
	fTextEntryRootName->SetAlignment(kTextLeft);
	fTextEntryRootName->SetText("proj_energy.root");
	fTextEntryRootName->Resize(368,fTextEntryRootName->GetDefaultHeight());
	fMainFrame1332->AddFrame(fTextEntryRootName, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryRootName->MoveResize(8, 130, 155, 25);
	// fTextEntryRootName->Connect("ReturnPressed()", "MyMainFrame", this, "DoProjection()"); 


	
	
	// Embedded canvas
	// [Unconditional Projection]
	fRootEmbeddedCanvasProjection = new TRootEmbeddedCanvas(0,fMainFrame1332,
															//504,102,
															800, 200, 
															kSunkenFrame);
	fRootEmbeddedCanvasProjection->SetName("fRootEmbeddedCanvasProjection");
	Int_t wfRootEmbeddedCanvasProjection = fRootEmbeddedCanvasProjection->GetCanvasWindowId();
	TCanvas *c132 = new TCanvas("c132", 10, 10, wfRootEmbeddedCanvasProjection);
	fRootEmbeddedCanvasProjection->AdoptCanvas(c132);
	fMainFrame1332->AddFrame(fRootEmbeddedCanvasProjection, new TGLayoutHints(//kLHintsLeft | kLHintsTop |
																			  kLHintsExpandX | kLHintsExpandY,
																			  2,2,2,2));
	fRootEmbeddedCanvasProjection->MoveResize(104,8,504,102);// original
	fRootEmbeddedCanvasProjection->MoveResize(170,8,800,200);

	gClient->GetColorByName("#e8e8e8",ucolor);

	// Sliders
	// zoom
	sliderZoom = new TGDoubleHSlider(fMainFrame1332,504,kDoubleScaleNo,-1,kHorizontalFrame | kSunkenFrame,ucolor);
	sliderZoom->SetName("sliderZoom");
	sliderZoom->SetRange(0, 3600);
	sliderZoom->SetPosition(10, 210); 
	fMainFrame1332->AddFrame(sliderZoom, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	sliderZoom->MoveResize(170,210,800,25);
	sliderZoom->Connect("PositionChanged()", "MyMainFrame", this, "DoZoom()"); 
	// label
	fLabelZoom = new TGLabel(fMainFrame1332,"Zoom");
	fLabelZoom->SetTextJustify(36);
	fLabelZoom->SetMargins(0,0,0,0);
	fLabelZoom->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelZoom, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelZoom->MoveResize(8,210,160,25);


	// fit range selector
	sliderFitRange = new TGDoubleHSlider(fMainFrame1332,600,kDoubleScaleNo,-1,kHorizontalFrame | kSunkenFrame,ucolor);
	sliderFitRange->SetName("sliderFitRange");
	sliderFitRange->SetRange(0, 3600); // +/- 50 keV around the expected centroid
	sliderFitRange->SetPosition(0, 3600); 
	fMainFrame1332->AddFrame(sliderFitRange, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	sliderFitRange->MoveResize(170,235,800,25);
	sliderFitRange->Connect("PositionChanged()", "MyMainFrame", this, "DoZoomFitRange()"); 
	
	// [Fit]
	fTextButtonFit = new TGTextButton(fMainFrame1332,"Fit",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonFit->SetTextJustify(36);
	fTextButtonFit->SetMargins(0,0,0,0);
	fTextButtonFit->SetWrapLength(-1);
	fTextButtonFit->Resize(88,27);
	fMainFrame1332->AddFrame(fTextButtonFit, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonFit->MoveResize(8,232,70,25);
	fTextButtonFit->Connect("Clicked()", "MyMainFrame", this, "DoFit()"); 
	//
	fLabelFitRange = new TGLabel(fMainFrame1332,"Fit Range");
	fLabelFitRange->SetTextJustify(36);
	fLabelFitRange->SetMargins(0,0,0,0);
	fLabelFitRange->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelFitRange, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelFitRange->MoveResize(80,232,80,25);

	// peak centroid selector
	sliderCent = new TGHSlider(fMainFrame1332,504,kSlider1 | kScaleBoth,-1,kHorizontalFrame);
	sliderCent->SetName("sliderCent");
	sliderCent->SetRange(0, 3600);
	sliderCent->SetPosition(10);
	fMainFrame1332->AddFrame(sliderCent, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	sliderCent->MoveResize(170,260,800,25);
	sliderCent->Connect("PositionChanged(Int_t)", "MyMainFrame", this, "DoSelectPeak(Int_t)"); 

	// Buttons
	// [Anchor]
	fTextButtonAnchor = new TGTextButton(fMainFrame1332,"Anc.",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonAnchor->SetTextJustify(36);
	fTextButtonAnchor->SetMargins(0,0,0,0);
	fTextButtonAnchor->SetWrapLength(-1);
	fTextButtonAnchor->Resize(88,27);
	fMainFrame1332->AddFrame(fTextButtonAnchor, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonAnchor->MoveResize(8,260,30,25);
	fTextButtonAnchor->Connect("Clicked()", "MyMainFrame", this, "DoPlaceAnchor()"); 
	// Status bar - Fit centroid
	fStatusBarFit = new TGStatusBar(fMainFrame1332,120,32);
	fStatusBarFit->SetName("Fit Centroid");
	fStatusBarFit->DrawBorder();
	fMainFrame1332->AddFrame(fStatusBarFit, 
							 new TGLayoutHints(kLHintsBottom | kLHintsExpandX));
	fStatusBarFit->MoveResize(45, 260, 120, 25); 
	// Status bar for coincident peaks
	fStatusBarCoinc = new TGStatusBar(fMainFrame1332,120,32);
	fStatusBarCoinc->SetName("Fit Centroid");
	fStatusBarCoinc->DrawBorder();
	fMainFrame1332->AddFrame(fStatusBarCoinc, 
							 new TGLayoutHints(kLHintsBottom | kLHintsExpandX));
	fStatusBarCoinc->MoveResize(90, 413, 70, 25); 
	// Status bar for the area of the fit peak
	fStatusBarArea = new TGStatusBar(fMainFrame1332,120,32);
	fStatusBarArea->SetName("Area");
	fStatusBarArea->DrawBorder();
	fMainFrame1332->AddFrame(fStatusBarArea, 
							 new TGLayoutHints(kLHintsBottom | kLHintsExpandX));
	fStatusBarArea->MoveResize(45, 290, 120, 25); 
	// label: area under the fit peak
	fLabelArea = new TGLabel(fMainFrame1332,"Area");
	fLabelArea->SetTextJustify(36);
	fLabelArea->SetMargins(0,0,0,0);
	fLabelArea->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelArea, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelArea->MoveResize(8,290,30,25);

	// Get the absolute intensities of gamma-rays
	// by placing an anchor at 885 keV in 1500 ms data
	// Number of decays - from 1500 ms data
	fTextEntryDecayNumber = new TGTextEntry(fMainFrame1332, "DecayNumber", -1);   
	fTextEntryDecayNumber->SetMaxLength(30);
	fTextEntryDecayNumber->SetAlignment(kTextLeft);
	
	fMainFrame1332->AddFrame(fTextEntryDecayNumber, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryDecayNumber->MoveResize(8, 320, 70, 25);
	// Error of number of decays - from 1500 ms data
	fTextEntryDecayNumberError = new TGTextEntry(fMainFrame1332, "DecayNumberError", -1);   
	fTextEntryDecayNumberError->SetMaxLength(30);
	fTextEntryDecayNumberError->SetAlignment(kTextLeft);
	fMainFrame1332->AddFrame(fTextEntryDecayNumberError, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryDecayNumberError->MoveResize(80, 320, 70, 25);


	// Number of gammas - from 1500 ms data
	fTextEntryGammaNumber = new TGTextEntry(fMainFrame1332, "GammaNumber", -1);   
	fTextEntryGammaNumber->SetMaxLength(30);
	fTextEntryGammaNumber->SetAlignment(kTextLeft);
	fMainFrame1332->AddFrame(fTextEntryGammaNumber, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryGammaNumber->MoveResize(8, 350, 70, 25);
	// Error of number of gammas - from 1500 ms data
	fTextEntryGammaNumberError = new TGTextEntry(fMainFrame1332, "GammaNumberError", -1);   
	fTextEntryGammaNumberError->SetMaxLength(30);
	fTextEntryGammaNumberError->SetAlignment(kTextLeft);
	fMainFrame1332->AddFrame(fTextEntryGammaNumberError, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryGammaNumberError->MoveResize(80, 350, 70, 25);

	// Prepare to calculate the intensities
	switch(NUCLEUSMASS) {
	case 33: printf("Now analyzing 33Na...\n\n");break;  
	case 32: printf("Now analyzing 32Na...\n\n");break;  
	case 31: printf("Now analyzing 31Na...\n\n");break;  
	}
	fTextEntryDecayNumber->SetText(Form("%.1lf", ref1500ms[NUCLEUSMASS-31][0]));
	fTextEntryDecayNumberError->SetText(Form("%.1lf", ref1500ms[NUCLEUSMASS-31][1]));
	fTextEntryGammaNumber->SetText(Form("%.1lf", ref1500ms[NUCLEUSMASS-31][2]));
	fTextEntryGammaNumberError->SetText(Form("%.1lf", ref1500ms[NUCLEUSMASS-31][3]));


	// initialize to prepare for the calculation
	// of abs. intensities
	stringstream stringValue[4];
	// ref. decay numbers/errors
	stringValue[0] << fTextEntryDecayNumber->GetText();
	stringValue[0] >> refDecayNumber;
	stringValue[1] << fTextEntryDecayNumberError->GetText();
	stringValue[1] >> refDecayNumberError;
	// ref. gamma numbers/errors
	stringValue[2] << fTextEntryGammaNumber->GetText();
	stringValue[2] >> refGammaNumber;
	stringValue[3] << fTextEntryGammaNumberError->GetText();
	stringValue[3] >> refGammaNumberError;
	// verbose
	printf("As ref.: Number of decays: %.1lf(%.1lf); Number of gamma-rays: %.1lf(%.1lf) \n",
		   refDecayNumber, refDecayNumberError,
		   refGammaNumber, refGammaNumberError); 


	// label
	fLabelStatusBarCoinc = new TGLabel(fMainFrame1332,"Coincidence");
	fLabelStatusBarCoinc->SetTextJustify(36);
	fLabelStatusBarCoinc->SetMargins(0,0,0,0);
	fLabelStatusBarCoinc->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelStatusBarCoinc, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelStatusBarCoinc->MoveResize(8,413,80,25);

	
	// some cells and labels
	// [Rebin then projection] 
	rebinProjection = new TGNumberEntry(fMainFrame1332, 0, 4, 990,
										TGNumberFormat::kNESInteger,
										TGNumberFormat::kNEANonNegative,
										TGNumberFormat::kNELLimitMinMax,
										1, 6); 
	rebinProjection->SetName("rebinProjection");
	rebinProjection->SetIntNumber(1); 
	fMainFrame1332->AddFrame(rebinProjection, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	rebinProjection->MoveResize(8,70,45,25);
	rebinProjection->Connect("ValueSet(Long_t)", "MyMainFrame", this,
							 "DoProjection()"); 
	// label
	fLabelRebin = new TGLabel(fMainFrame1332,"Rebin");
	fLabelRebin->SetTextJustify(36);
	fLabelRebin->SetMargins(0,0,0,0);
	fLabelRebin->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelRebin, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelRebin->MoveResize(56,70,40,25);

	// [Set Sigma]
	setSigma = new TGNumberEntry(fMainFrame1332, 0, 4, 990, // (Double_t) 0,3,-1,(TGNumberFormat::EStyle) 5);
								 TGNumberFormat::kNESInteger,
								 TGNumberFormat::kNEANonNegative,
								 TGNumberFormat::kNELLimitMinMax,
								 1, 6); 								   								 
	setSigma->SetName("setSigma");
	fMainFrame1332->AddFrame(setSigma, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	setSigma->MoveResize(8,383,45,25);
	setSigma->SetIntNumber(4);

	// label
	fLabelSigma = new TGLabel(fMainFrame1332,"Sigma");
	fLabelSigma->SetTextJustify(36);
	fLabelSigma->SetMargins(0,0,0,0);
	fLabelSigma->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelSigma, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelSigma->MoveResize(55,383,50,25);

	// [Gate]
	fTextButtonGate = new TGTextButton(fMainFrame1332,"Gate",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonGate->SetTextJustify(36);
	fTextButtonGate->SetMargins(0,0,0,0);
	fTextButtonGate->SetWrapLength(-1);
	fTextButtonGate->Resize(88,25);
	fMainFrame1332->AddFrame(fTextButtonGate, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonGate->MoveResize(8,443,155,25);
	fTextButtonGate->Connect("Clicked()", "MyMainFrame", this, "DoGate()"); 

	// [After subtraction]
	fRootEmbeddedCanvasNet = new TRootEmbeddedCanvas(0,fMainFrame1332,248,102,kSunkenFrame);
	fRootEmbeddedCanvasNet->SetName("fRootEmbeddedCanvasNet");
	wfRootEmbeddedCanvasNet = fRootEmbeddedCanvasNet->GetCanvasWindowId();
	c133 = new TCanvas("c133", 10, 10, wfRootEmbeddedCanvasNet);
	fRootEmbeddedCanvasNet->AdoptCanvas(c133);
	fMainFrame1332->AddFrame(fRootEmbeddedCanvasNet, new TGLayoutHints(kLHintsLeft | kLHintsTop
																	   | kLHintsExpandX | kLHintsExpandY,
																	   2,2,2,2));
	fRootEmbeddedCanvasNet->MoveResize(580,295,390,175);
	c133->SetLogx();
	
	// [Gated vs. Background]
   	fRootEmbeddedCanvasOverlap = new TRootEmbeddedCanvas(0,fMainFrame1332,248,102,kSunkenFrame);
	fRootEmbeddedCanvasOverlap->SetName("fRootEmbeddedCanvasOverlap");
	Int_t wfRootEmbeddedCanvasOverlap = fRootEmbeddedCanvasOverlap->GetCanvasWindowId();
	TCanvas *c134 = new TCanvas("c134", 10, 10, wfRootEmbeddedCanvasOverlap);
	fRootEmbeddedCanvasOverlap->AdoptCanvas(c134);
	fMainFrame1332->AddFrame(fRootEmbeddedCanvasOverlap, new TGLayoutHints(kLHintsLeft | kLHintsTop
																		   | kLHintsExpandX | kLHintsExpandY,
																		   2,2,2,2));
	fRootEmbeddedCanvasOverlap->MoveResize(170,295,390,175);
	c134->SetLogx(); 
	
	// [==|===] Slider to move background
	sliderSubtract = new TGHSlider(fMainFrame1332,504,kSlider1 | kScaleBoth,-1,kHorizontalFrame);
	sliderSubtract->SetName("sliderSubtract");
	sliderSubtract->SetRange(-30, 30); 
	sliderSubtract->SetPosition(0);
	fMainFrame1332->AddFrame(sliderSubtract, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	sliderSubtract->MoveResize(170,470,800,25);
	sliderSubtract->Connect("PositionChanged(Int_t)", "MyMainFrame", this, "DoMoveBackground()"); 
	
	// embedded canvas - overall 
	fRootEmbeddedCanvasCurve = new TRootEmbeddedCanvas(0,fMainFrame1332,504,102,kSunkenFrame);
	fRootEmbeddedCanvasCurve->SetName("fRootEmbeddedCanvasCurve");
	wfRootEmbeddedCanvasCurve = fRootEmbeddedCanvasCurve->GetCanvasWindowId();
	c135 = new TCanvas("c135", 10, 10, wfRootEmbeddedCanvasCurve);
	fRootEmbeddedCanvasCurve->AdoptCanvas(c135);
	fMainFrame1332->AddFrame(fRootEmbeddedCanvasCurve, new TGLayoutHints(kLHintsLeft | kLHintsTop
																		 | kLHintsExpandX | kLHintsExpandY,
																		 2,2,2,2));
	fRootEmbeddedCanvasCurve->MoveResize(170,500,800,200);
	c135->SetLogx();
	c135->SetLogy(); 

	// fit halflife of gated peak
	// entry of expected half-life
	fTextEntryExpectedHalflife = new TGTextEntry(fMainFrame1332, "Halflife", -1);   
	fTextEntryExpectedHalflife->SetMaxLength(6);
	fTextEntryExpectedHalflife->SetAlignment(kTextLeft);
	fTextEntryExpectedHalflife->SetText("12.5");
	fTextEntryExpectedHalflife->Resize(368,fTextEntryExpectedHalflife->GetDefaultHeight());
	fMainFrame1332->AddFrame(fTextEntryExpectedHalflife, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryExpectedHalflife->MoveResize(8, 500, 60, 27);
	// label of this entry
	fLabelFitHalflife = new TGLabel(fMainFrame1332,"(ms)");
	fLabelFitHalflife->SetTextJustify(36);
	fLabelFitHalflife->SetMargins(0,0,0,0);
	fLabelFitHalflife->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelFitHalflife, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelFitHalflife->MoveResize(72,500,30,27);
	// [Halflife]
	fTextButtonHalflife = new TGTextButton(fMainFrame1332,"Halflife",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonHalflife->SetTextJustify(36);
	fTextButtonHalflife->SetMargins(0,0,0,0);
	fTextButtonHalflife->SetWrapLength(-1);
	fTextButtonHalflife->Resize(88,27);
	fMainFrame1332->AddFrame(fTextButtonHalflife, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonHalflife->MoveResize(110,500,55,27);
	fTextButtonHalflife->Connect("Clicked()", "MyMainFrame", this, "DoHalflife()"); 
	// Status bar - halflife gated on characteristic peaks
	fStatusBarHalflife = new TGStatusBar(fMainFrame1332,120,32);
	fStatusBarHalflife->SetName("Halflife");
	fStatusBarHalflife->DrawBorder();
	fMainFrame1332->AddFrame(fStatusBarHalflife, 
							 new TGLayoutHints(kLHintsBottom | kLHintsExpandX));
	fStatusBarHalflife->MoveResize(8, 530, 100, 27); 
	// label of this entry
	fLabelFitHalflife = new TGLabel(fMainFrame1332,"(ms)");
	fLabelFitHalflife->SetTextJustify(36);
	fLabelFitHalflife->SetMargins(0,0,0,0);
	fLabelFitHalflife->SetWrapLength(-1);
	fMainFrame1332->AddFrame(fLabelFitHalflife, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelFitHalflife->MoveResize(110,530,30,27);

	// Histogram Name of The Energy Spectrum
	fTextEntryPeakRecorder = new TGTextEntry(fMainFrame1332, "PeakFinder", -1);   
	fTextEntryPeakRecorder->SetMaxLength(30);
	fTextEntryPeakRecorder->SetAlignment(kTextLeft);
	fTextEntryPeakRecorder->Resize(368,fTextEntryPeakRecorder->GetDefaultHeight());
	fMainFrame1332->AddFrame(fTextEntryPeakRecorder, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryPeakRecorder->MoveResize(8, 560, 155, 25);

	// [Record]
	// output associated information of a peak into a text file
	// [Energy] [Energy Err.] [Area] [Area Err.] [Intensity] [Intensity Err.]
	// all calculation will be done by clicking "fTextButtonRecord"
	fTextButtonRecord = new TGTextButton(fMainFrame1332,"Mark Peak",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonRecord->SetTextJustify(36);
	fTextButtonRecord->SetMargins(0,0,0,0);
fTextButtonRecord->SetWrapLength(-1);
	fTextButtonRecord->Resize(88,27);
	fMainFrame1332->AddFrame(fTextButtonRecord, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonRecord->MoveResize(8,590,155,27);
	fTextButtonRecord->Connect("Clicked()", "MyMainFrame", this, "DoRecordPeak()"); 

	
	// [Entry of matrix to be recorded]
	TGGC *uGC;
	TGFont *ufont;
	ufont = gClient->GetFont("-*-helvetica-medium-r-*-*-12-*-*-*-*-*-iso8859-1");



	////////////////////////////////////////////////////////////////////////////////////////////////////
	// [Exit] 
	fTextButtonExit = new TGTextButton(fMainFrame1332,"Exit", "gApplication->Terminate(0)"); 
	fTextButtonExit->SetTextJustify(36);
	fTextButtonExit->SetMargins(0,0,0,0);
	fTextButtonExit->SetWrapLength(-1);
	fTextButtonExit->Resize(88,25);
	fMainFrame1332->AddFrame(fTextButtonExit, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonExit->MoveResize(8,670,155,25);
	
	fMainFrame1332->AddFrame(fLabelSigma, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));

	fMainFrame2741->AddFrame(fMainFrame1332, new TGLayoutHints(kLHintsExpandX | kLHintsExpandY));
	fMainFrame1332->MoveResize(0,0,1000, 800); 

	fMainFrame2741->SetMWMHints(kMWMDecorAll,
								kMWMFuncAll,
								kMWMInputModeless);
	fMainFrame2741->MapSubwindows();

	fMainFrame2741->Resize(fMainFrame2741->GetDefaultSize());
	fMainFrame2741->MapWindow();
	fMainFrame2741->Resize(1000, 750);
}

	


void SingleGamLog2(const char* fName, unsigned int NUCLEUSMASS) {
	gErrorIgnoreLevel = kWarning; 
	gStyle->SetOptStat(0000);
	
	TFile *inroot = new TFile(fName, "READ");
	inroot->ls();

	new MyMainFrame(inroot, NUCLEUSMASS);	
}  
