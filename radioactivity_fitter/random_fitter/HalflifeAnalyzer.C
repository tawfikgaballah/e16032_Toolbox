// Mainframe macro generated from application: /home/yongchi/ROOT/root-build/bin/root.exe
// By ROOT version 6.14/06 on 2020-05-25 21:15:40

// Author: Yongchi Xiao
// Created: 06/2020

#ifndef ROOT_TGDockableFrame
#include "TGDockableFrame.h"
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
#ifndef ROOT_TGColorSelect
#include "TGColorSelect.h"
#endif
#ifndef ROOT_TGButton
#include "TGButton.h"
#endif
#ifndef ROOT_TRootContextMenu
#include "TRootContextMenu.h"
#endif
#ifndef ROOT_TGFSComboBox
#include "TGFSComboBox.h"
#endif
#ifndef ROOT_TGLabel
#include "TGLabel.h"
#endif
#ifndef ROOT_TGProgressBar
#include "TGProgressBar.h"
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

#include "Riostream.h"

// headers needed directly by this script
#include"Nuclei.hpp"
#include"DecayCascade.hpp"
#include"Fitter.hpp"

class MyMainFrame {
private:
	// GUI stuff
	TGMainFrame *fMainFrame1538;
	TRootEmbeddedCanvas *fRootEmbeddedCanvasCurve;
	Int_t wfRootEmbeddedCanvasCurve;
	TCanvas *c123;
	TRootEmbeddedCanvas *fRootEmbeddedCanvasFitResidues;
	Int_t wfRootEmbeddedCanvasFitResidues;
	TCanvas *c124;
	TRootEmbeddedCanvas *fRootEmbeddedCanvasCollection;
	Int_t wfRootEmbeddedCanvasCollection;
	TCanvas *c125;
	TGComboBox *fComboBoxHistTime;
	TGHProgressBar *fHProgressBar;
	TGTextEntry *fTextEntryMother;
	TGLabel *fLabelMother;
	TGTextEntry *fTextEntryIterations; 
	TGLabel *fLabelIterations; 
	TGTextButton *fTextButtonFit;
	TGTextEntry *fTextEntryFitRange;
	TGLabel *fLabelFitRange; 
	TGTextButton *fTextButtonSave;
	TGTextButton *fTextButtonExit;
	TGStatusBar *fStatusBarExp;
	TGStatusBar *fStatusBarFit; 
	
private:
	Nucleus *nucl[6]; 
	TFile *inroot; 
	TH1D *h1DecayTime; 
	TH1D *h1FitResidues;
	TF1 *fZero;
	TH1D *h1FitResult; 
	TH2D *h2FitResult; 
	unsigned int numEntries; 
	
private:
	// user-defined class
	// for fitting the halflife
	//_____Prepare decay cascade_____                                                                                          
    DecayCascade *dc;
	Fitter *f; 
	
public:
	// slot functions
	void DoLoad(Int_t); 
	void DoFit();
	void DoSave();

public:
	MyMainFrame(const char*);
	~MyMainFrame(); 
};

void MyMainFrame::DoLoad(Int_t t) {
	TH1D *h1_ = new TH1D(); 
	inroot->GetObject(inroot->GetListOfKeys()->At(t)->GetName(), h1_);
	h1DecayTime = new TH1D();
	h1DecayTime->Add(h1_);
	h1DecayTime->GetXaxis()->SetNdivisions(108);
	h1DecayTime->GetXaxis()->SetLabelSize(0.065); 
	h1DecayTime->GetYaxis()->SetNdivisions(108);
	h1DecayTime->GetYaxis()->SetLabelSize(0.065); 
	h1DecayTime->SetMinimum(5e-1); 
	
	c123->cd();
	c123->SetLogy(); 
	h1DecayTime->Draw("hist");
	c123->Update();

	c124->Clear();
	c124->Update();
	c125->Clear();
	c125->Update();
	h2FitResult->Reset("ICESM");
	h2FitResult->GetXaxis()->UnZoom(); 
	h2FitResult->GetYaxis()->UnZoom(); 
	fHProgressBar->SetPosition(0);
	numEntries = 0; 
}
void MyMainFrame::DoFit() {

	// inside a loop (a lot of interations)
	stringstream ssit;
	ssit << fTextEntryIterations->GetText();
	unsigned int numIterations;
	ssit >> numIterations;

	// determine the mother and descendent nuclei
	// parse the name of the nucleus
	string element    = texttools::GetTextFromStrings(fTextEntryMother->GetText());
	unsigned int iniA = texttools::GetIntegersFromStrings(fTextEntryMother->GetText()); 
	unsigned int iniZ = texttools::FindElementZ(element);
	unsigned int iniN = iniA - iniZ;

	// mother
	nucl[0] = roottools::GetNucleus(iniZ, iniN);
	// daughter
	nucl[1] = roottools::GetNucleus(iniZ+1, iniN-1); 
	nucl[2] = roottools::GetNucleus(iniZ+1, iniN-2);
	// granddaughter
	nucl[3] = roottools::GetNucleus(iniZ+2, iniN-2); 
	nucl[4] = roottools::GetNucleus(iniZ+2, iniN-3); 
	nucl[5] = roottools::GetNucleus(iniZ+2, iniN-4);

	// // show expected halflife in the status bar
	// fStatusBarExp->SetText(Form("%.1lf(%.1lf)",
	// 							nucl[0]->halflife,
	// 							nucl[0]->halflifeError)); 
	
	stringstream ss;
	ss << fTextEntryFitRange->GetText();
	double fitRange;
	ss >> fitRange; 
	
	numEntries += numIterations; 
	for(int iteration = 0;
		iteration < numIterations;
		iteration++) {
		// // verbose
		// printf("\n\nThis is the No.%d fit: \n", i); 
		// Prepare to fit
		// _____Decay cascade_____
		// 1 mother nucleus, 2 daughter nuclei and 3 granddaughter
		// by default
		dc = new DecayCascade(1000, nucl); 
		dc->SetTimeWin(fitRange); // fit range in ms    

		// _____Fitter_____
		f = new Fitter(dc, // the decay cascade
					   h1DecayTime, 
					   "ROLQ"); // fit option

		//_____Prepare decay cascade_____
		int shift[9] = {0, 0, 0,
						0, 0, 0,
						0, 0, 0};
		dc->ShiftBranchingRatios();

		// dc->InitializeParams(); // this is where halflives of descendents are fixed
		dc->InitializeRandomParams(); // do the above in a random way
		dc->InitializeActivities();
		f->ConstrainParams(1000); // if < 1000, then fix the halflife as input
	
		// _____Fit_____
		f->Fit(); 
		// show fit result in the status bar
		fStatusBarFit->SetText(Form("%.1lf(%.1lf)",
									0.693/f->GetFitFunction()->GetParameter(2),
									f->GetFitFunction()->GetParError(2)/f->GetFitFunction()->GetParameter(2)*0.693/f->GetFitFunction()->GetParameter(2))); 

		
		// _____Draw_____
		c123->cd();
		h1DecayTime->GetXaxis()->SetRangeUser(0, fitRange);
		h1DecayTime->SetMinimum(5e-1);
		h1DecayTime->Draw("hist"); 
		TF1 *fTotal = f->GetFitFunction();
		fTotal->Draw("same"); // this is where to the the parameters and errors
		TF1 *fMother = f->GetDecayCascade()->GetMotherActiv();
		fMother->Draw("same");
		TF1 *fDaughter1 = f->GetDecayCascade()->GetDaughterActiv(1);
		fDaughter1->Draw("same");
		TF1 *fDaughter2 = f->GetDecayCascade()->GetDaughterActiv(2);
		fDaughter2->Draw("same");
		TF1 *fGranddaughter1 = f->GetDecayCascade()->GetGranddaughterActiv(1);
		fGranddaughter1->Draw("same");
		TF1 *fGranddaughter2 = f->GetDecayCascade()->GetGranddaughterActiv(2);
		fGranddaughter2->Draw("same");
		TF1 *fGranddaughter3 = f->GetDecayCascade()->GetGranddaughterActiv(3);
		fGranddaughter3->Draw("same");
		TF1 *fConstBackground = f->GetDecayCascade()->GetConstBackground();
		fConstBackground->Draw("same");
		c123->Update();

		// _____Fit Residues_____
		h1FitResidues = new TH1D("", "",
								 (int)(fitRange+1),
								 0, (int)(fitRange+1));
		for(int i = 0; i < (int)fitRange; i++) {
			h1FitResidues->Fill(i, (fTotal->Eval(i)-h1DecayTime->GetBinContent(h1DecayTime->GetXaxis()->FindBin(i)))/h1DecayTime->GetBinError(h1DecayTime->GetXaxis()->FindBin(i)));
		}
		h1FitResidues->SetMarkerStyle(21);
		h1FitResidues->GetYaxis()->SetRangeUser(-5, 5);
		h1FitResidues->GetXaxis()->SetNdivisions(108);
		h1FitResidues->GetXaxis()->SetLabelSize(0.12); 
		h1FitResidues->GetYaxis()->SetNdivisions(108);
		h1FitResidues->GetYaxis()->SetLabelSize(0.12); 	
		c124->cd(); 
		h1FitResidues->Draw("hist p");
		fZero->Draw("same"); 
		c124->Update(); 

		// show the fit result
		// chisq vs. halflife
		c125->cd();
		h2FitResult->GetXaxis()->SetNdivisions(108);
		h2FitResult->GetXaxis()->SetLabelSize(0.085); 
		h2FitResult->GetYaxis()->SetNdivisions(108);
		h2FitResult->GetYaxis()->SetLabelSize(0.085);
		h2FitResult->GetYaxis()->SetRangeUser(0, 2500); 

		// if(h1FitResult->GetBinContent(h1FitResult->GetXaxis()->F
		// 							  indBin(0.693/fTotal->GetParameter(2))) == 0) {
		// h1FitResult->SetBinContent(h1FitResult->GetXaxis()->FindBin(0.693/fTotal->GetParameter(2)),
		// 						   fTotal->GetChisquare());		
		// }
		// h1FitResult->SetMarkerStyle(21);
		// h1FitResult->Draw("hist p");

		h2FitResult->Fill(0.693/fTotal->GetParameter(2), 
						  fTotal->GetChisquare());
		h2FitResult->Draw("box");
		c125->Update(); 

		fHProgressBar->SetRange(0, (double)numIterations); 
		fHProgressBar->SetPosition((double)iteration+1); ///(double)numIterations);
		// fHProgressBar->Increment(1/(double)numIterations); 
		fHProgressBar->ShowPos(true); 
	}

	
}
void MyMainFrame::DoSave() {
	TFile *outroot = new TFile("Chisq_vs_halflfie.root",
							   "UPDATE");
	TH2D *h2 = new TH2D();
	h2->Add(h2FitResult);
	h2->SetName(Form("h2Chisq%s", fTextEntryMother->GetText())); 
	h2FitResult->Write(Form("h2Chisq%s_%dEntries",
							fTextEntryMother->GetText(),
							numEntries));

	outroot->Close(); 
}

MyMainFrame::~MyMainFrame() {
	inroot->Close();
}

MyMainFrame::MyMainFrame(const char* fName)
{
	inroot = new TFile(fName, "READ"); 	

	// initialization
	for(int i = 0; i < 6; i++) {
		nucl[i] = 0; 
	}
	h1DecayTime = 0; 
	h1FitResidues = 0; 
	fZero = new TF1("fZero", "[0]", 0, 1e5);
	fZero->FixParameter(0, 0);
	// h1FitResult = new TH1D("h1FitResult", "", //";T_{1/2} (ms);#chi^{2}",
	// 					   300, 0, 30); // 20 refers to 20 ms
	h2FitResult = new TH2D("h2FitResult", "",
						   3000, 0, 30,
						   5000, 0, 2500); 
	numEntries = 0; 
	
	// main frame
	fMainFrame1538 = new TGMainFrame(gClient->GetRoot(),10,10,kMainFrame | kVerticalFrame);
	fMainFrame1538->SetName("fMainFrame1538");
	fMainFrame1538->SetLayoutBroken(kTRUE);

	// embedded canvas
	fRootEmbeddedCanvasCurve = new TRootEmbeddedCanvas(0,fMainFrame1538,630,185,kSunkenFrame);
	fRootEmbeddedCanvasCurve->SetName("fRootEmbeddedCanvasCurve");
	Int_t wfRootEmbeddedCanvasCurve = fRootEmbeddedCanvasCurve->GetCanvasWindowId();
	c123 = new TCanvas("c123", 10, 10, wfRootEmbeddedCanvasCurve);
	fRootEmbeddedCanvasCurve->AdoptCanvas(c123);
	fMainFrame1538->AddFrame(fRootEmbeddedCanvasCurve, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fRootEmbeddedCanvasCurve->MoveResize(160,5,630,185);

	// embedded canvas
	fRootEmbeddedCanvasFitResidues = new TRootEmbeddedCanvas(0,fMainFrame1538,630,105,kSunkenFrame);
	fRootEmbeddedCanvasFitResidues->SetName("fRootEmbeddedCanvasFitResidues");
	Int_t wfRootEmbeddedCanvasFitResidues = fRootEmbeddedCanvasFitResidues->GetCanvasWindowId();
	c124 = new TCanvas("c124", 10, 10, wfRootEmbeddedCanvasFitResidues);
	fRootEmbeddedCanvasFitResidues->AdoptCanvas(c124);
	fMainFrame1538->AddFrame(fRootEmbeddedCanvasFitResidues, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fRootEmbeddedCanvasFitResidues->MoveResize(160,200,630,105);

	// Status bar - Expected halflife
	fStatusBarExp = new TGStatusBar(fMainFrame1538,120, 27);
	fStatusBarExp->SetName("Expected Halflife");
	fStatusBarExp->DrawBorder();
	fMainFrame1538->AddFrame(fStatusBarExp,
							 new TGLayoutHints(kLHintsBottom | kLHintsExpandX));
	fStatusBarExp->MoveResize(8, 200, 144, 27);
	// Status bar - Fit halflife
	fStatusBarFit = new TGStatusBar(fMainFrame1538,120, 27);
	fStatusBarFit->SetName("Fit Halflife");
	fStatusBarFit->DrawBorder();
	fMainFrame1538->AddFrame(fStatusBarFit,
							 new TGLayoutHints(kLHintsBottom | kLHintsExpandX));
	fStatusBarFit->MoveResize(8, 230, 144, 27); 
	
	// embedded canvas
	fRootEmbeddedCanvasCollection = new TRootEmbeddedCanvas(0,fMainFrame1538,630,155,kSunkenFrame);
	fRootEmbeddedCanvasCollection->SetName("fRootEmbeddedCanvasCollection");
	Int_t wfRootEmbeddedCanvasCollection = fRootEmbeddedCanvasCollection->GetCanvasWindowId();
	c125 = new TCanvas("c125", 10, 10, wfRootEmbeddedCanvasCollection);
	fRootEmbeddedCanvasCollection->AdoptCanvas(c125);
	fMainFrame1538->AddFrame(fRootEmbeddedCanvasCollection, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fRootEmbeddedCanvasCollection->MoveResize(160,315,630,155);

	ULong_t ucolor;        // will reflect user color changes
	gClient->GetColorByName("#ffffff",ucolor);

	// combo box
	fComboBoxHistTime = new TGComboBox(fMainFrame1538,-1,kHorizontalFrame | kSunkenFrame | kOwnBackground);
	fComboBoxHistTime->SetName("fComboBoxHistTime");
	int total = 0;
    TKey *key;
    TIter next((TList *)inroot->GetListOfKeys());
    while ((bool)(key = (TKey *)next())) {
        TClass *cl = gROOT->GetClass(key->GetClassName());
        if(cl->InheritsFrom("TH1D")) {
            TH1D *h = (TH1D*)key->ReadObj();
            // printf("Matrix found: %s \n", h->GetName());
            fComboBoxHistTime->AddEntry(h->GetName(), total++);
        }
    }
	fComboBoxHistTime->Resize(144,27);
	fComboBoxHistTime->Select(-1);
	fMainFrame1538->AddFrame(fComboBoxHistTime, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fComboBoxHistTime->MoveResize(8,5,144,27);
	fComboBoxHistTime->Connect("Selected(Int_t)", "MyMainFrame", this, "DoLoad(Int_t)"); 
	
	// Progress bar
	fHProgressBar = new TGHProgressBar(fMainFrame1538, TGProgressBar::EBarType::kFancy, 
									   490);
	fHProgressBar->SetName("fHProgressBar"); 
	fHProgressBar->SetFillType(TGHProgressBar::kBlockFill);

	gClient->GetColorByName("#ffffff",ucolor);
	fHProgressBar->SetBackgroundColor(ucolor);
	fHProgressBar->SetBarColor("green"); 
	fHProgressBar->SetPosition(0);
	fHProgressBar->SetFillType(TGProgressBar::EFillType::kSolidFill); 
	fMainFrame1538->AddFrame(fHProgressBar, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fHProgressBar->MoveResize(160,476,490,25);

	TGFont *ufont;         // will reflect user font changes
	ufont = gClient->GetFont("-*-helvetica-medium-r-*-*-12-*-*-*-*-*-iso8859-1");

	TGGC   *uGC;           // will reflect user GC changes
	// graphics context changes
	GCValues_t valEntryMother;
	valEntryMother.fMask = kGCForeground | kGCBackground | kGCFillStyle | kGCFont | kGCGraphicsExposures;
	gClient->GetColorByName("#000000",valEntryMother.fForeground);
	gClient->GetColorByName("#e8e8e8",valEntryMother.fBackground);
	valEntryMother.fFillStyle = kFillSolid;
	valEntryMother.fFont = ufont->GetFontHandle();
	valEntryMother.fGraphicsExposures = kFALSE;
	uGC = gClient->GetGC(&valEntryMother, kTRUE);
	fTextEntryMother = new TGTextEntry(fMainFrame1538, new TGTextBuffer(14),-1,uGC->GetGC(),ufont->GetFontStruct(),kSunkenFrame | kOwnBackground);
	fTextEntryMother->SetMaxLength(4096);
	fTextEntryMother->SetAlignment(kTextLeft);
	fTextEntryMother->SetText("32Na");
	fTextEntryMother->Resize(72,fTextEntryMother->GetDefaultHeight());
	fMainFrame1538->AddFrame(fTextEntryMother, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryMother->MoveResize(80,40,72,27);
	fLabelMother = new TGLabel(fMainFrame1538,"M. Nucl.");
	fLabelMother->SetTextJustify(36);
	fLabelMother->SetMargins(0,0,0,0);
	fLabelMother->SetWrapLength(-1);
	fMainFrame1538->AddFrame(fLabelMother, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelMother->MoveResize(8,40,64,27);

	// Fit range
	fTextEntryFitRange = new TGTextEntry(fMainFrame1538, new TGTextBuffer(14),-1,uGC->GetGC(),ufont->GetFontStruct(),kSunkenFrame | kOwnBackground);
	fTextEntryFitRange->SetMaxLength(4096);
	fTextEntryFitRange->SetAlignment(kTextLeft);
	fTextEntryFitRange->SetText("200");
	fTextEntryFitRange->Resize(72,fTextEntryFitRange->GetDefaultHeight());
	fMainFrame1538->AddFrame(fTextEntryFitRange, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryFitRange->MoveResize(80,75,72,27);
	// associated labels
	fLabelFitRange = new TGLabel(fMainFrame1538,"Fit Range");
	fLabelFitRange->SetTextJustify(36);
	fLabelFitRange->SetMargins(0,0,0,0);
	fLabelFitRange->SetWrapLength(-1);
	fMainFrame1538->AddFrame(fLabelFitRange, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelFitRange->MoveResize(8,75,64,27);

	// [Fit]
	fTextButtonFit = new TGTextButton(fMainFrame1538,"Fit Halflife",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonFit->SetTextJustify(36);
	fTextButtonFit->SetMargins(0,0,0,0);
	fTextButtonFit->SetWrapLength(-1);
	fTextButtonFit->Resize(144,27);
	fMainFrame1538->AddFrame(fTextButtonFit, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonFit->MoveResize(8,160,144,27);
	fTextButtonFit->Connect("Clicked()", "MyMainFrame", this, "DoFit()"); 
	
	// [Save]
	fTextButtonSave = new TGTextButton(fMainFrame1538,"Save",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonSave->SetTextJustify(36);
	fTextButtonSave->SetMargins(0,0,0,0);
	fTextButtonSave->SetWrapLength(-1);
	fTextButtonSave->Resize(136,27);
	fMainFrame1538->AddFrame(fTextButtonSave, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonSave->MoveResize(656,476,136,27);
	fTextButtonSave->Connect("Clicked()", "MyMainFrame", this, "DoSave()"); 
	
	ufont = gClient->GetFont("-*-helvetica-medium-r-*-*-12-*-*-*-*-*-iso8859-1");

	// graphics context changes
	GCValues_t valEntryFitRange;
	valEntryFitRange.fMask = kGCForeground | kGCBackground | kGCFillStyle | kGCFont | kGCGraphicsExposures;
	gClient->GetColorByName("#000000",valEntryFitRange.fForeground);
	gClient->GetColorByName("#e8e8e8",valEntryFitRange.fBackground);
	valEntryFitRange.fFillStyle = kFillSolid;
	valEntryFitRange.fFont = ufont->GetFontHandle();
	valEntryFitRange.fGraphicsExposures = kFALSE;
	uGC = gClient->GetGC(&valEntryFitRange, kTRUE);


	// [Exit]
	fTextButtonExit = new TGTextButton(fMainFrame1538,"Exit","gApplication->Terminate(0)"); 
	fTextButtonExit->SetTextJustify(36);
	fTextButtonExit->SetMargins(0,0,0,0);
	fTextButtonExit->SetWrapLength(-1);
	fTextButtonExit->Resize(144,27);
	fMainFrame1538->AddFrame(fTextButtonExit, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonExit->MoveResize(8,476,144,27);

	ufont = gClient->GetFont("-*-helvetica-medium-r-*-*-12-*-*-*-*-*-iso8859-1");

	// graphics context changes
	GCValues_t valEntryIterations;
	valEntryIterations.fMask = kGCForeground | kGCBackground | kGCFillStyle | kGCFont | kGCGraphicsExposures;
	gClient->GetColorByName("#000000",valEntryIterations.fForeground);
	gClient->GetColorByName("#e8e8e8",valEntryIterations.fBackground);
	valEntryIterations.fFillStyle = kFillSolid;
	valEntryIterations.fFont = ufont->GetFontHandle();
	valEntryIterations.fGraphicsExposures = kFALSE;
	uGC = gClient->GetGC(&valEntryIterations, kTRUE);

	// Iterations
	fTextEntryIterations = new TGTextEntry(fMainFrame1538, new TGTextBuffer(14),-1,uGC->GetGC(),ufont->GetFontStruct(),kSunkenFrame | kOwnBackground);
	fTextEntryIterations->SetMaxLength(4096);
	fTextEntryIterations->SetAlignment(kTextLeft);
	fTextEntryIterations->SetText("1");
	fTextEntryIterations->Resize(72,fTextEntryIterations->GetDefaultHeight());
	fMainFrame1538->AddFrame(fTextEntryIterations, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryIterations->MoveResize(80,110,72,27);
	// associated labels
	fLabelIterations = new TGLabel(fMainFrame1538,"Iterations");
	fLabelIterations->SetTextJustify(36);
	fLabelIterations->SetMargins(0,0,0,0);
	fLabelIterations->SetWrapLength(-1);
	fMainFrame1538->AddFrame(fLabelIterations, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelIterations->MoveResize(8,110,64,27);

	fMainFrame1538->SetMWMHints(kMWMDecorAll,
								kMWMFuncAll,
								kMWMInputModeless);
	fMainFrame1538->MapSubwindows();

	fMainFrame1538->Resize(fMainFrame1538->GetDefaultSize());
	fMainFrame1538->MapWindow();
	fMainFrame1538->Resize(798,505);





	
	

	
	
}  


void HalflifeAnalyzer(const char *fName) {
	gErrorIgnoreLevel = kWarning;
	gStyle->SetOptStat(0000);

	new MyMainFrame(fName); 
}
