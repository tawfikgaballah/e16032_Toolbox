// Mainframe macro generated from application: /home/yongchi/ROOT/root-build/bin/root.exe
// By ROOT version 6.14/06 on 2020-04-27 21:49:16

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

#include "Riostream.h"

#define MATRIXDIM 20000
#define BINNUM 10000
#define SLIDERINITWIDTH 2000

class MyMainFrame {
private:
	RQ_OBJECT("MyMainFrame");
private:
	TGMainFrame *fMainFrame1300;
	TGCompositeFrame *fMainFrame1332; 
	TRootEmbeddedCanvas *fRootEmbeddedCanvas;
	Int_t wfRootEmbeddedCanvas; 
	TCanvas *c123;
	TGDoubleHSlider *fHSlider;
	TGDoubleVSlider *fVSlider;
	TGComboBox *fComboBoxLoad; 
	TGNumberEntry *fNumberEntryRebinX;
	TGNumberEntry *fNumberEntryRebinY;
	TGLabel *fLabelRebinX;
	TGLabel *fLabelRebinY;
	TGTextEntry *fTextEntryDrawOption; 
	TGTextButton *fTextButtonPlot;
	TGTextButton *fTextButtonExit;
	TGTextEntry *fTextEntryBorder;
	TGTextButton *fTextButtonUnzoom;
	
private:
	TFile *myroot;
	TH2D *h2Matrix_; 
	TH2D *h2Matrix; 

public: // functions as slot
	void DoLoad(Int_t); 
	void DoPlot(); 
	void DoZoom();
	void DoRezoom(); 
	void DoUnzoom(); 
	
public:
	MyMainFrame(TFile *);
	virtual ~MyMainFrame(); 
};

void MyMainFrame::DoLoad(Int_t t) {
	// get 2-D matrix
    h2Matrix_ = new TH2D();
    myroot->GetObject(myroot->GetListOfKeys()->At(t)->GetName(), h2Matrix_);
    h2Matrix = new TH2D("h2Matrix", "",
                        BINNUM, 0, MATRIXDIM,
						BINNUM, 0, MATRIXDIM); 
    h2Matrix->Add(h2Matrix_);
	TH2D *h2 = new TH2D();
	h2->Add(h2Matrix); 
    h2->GetXaxis()->SetRangeUser(0, MATRIXDIM);
    h2->GetYaxis()->SetRangeUser(0, MATRIXDIM);
	h2->RebinX((int)fNumberEntryRebinX->GetNumber()); 
	h2->RebinY((int)fNumberEntryRebinY->GetNumber());

	// plot
	fRootEmbeddedCanvas->GetCanvas()->cd();
	h2->Draw(fTextEntryDrawOption->GetText()); 
	fRootEmbeddedCanvas->GetCanvas()->Update(); 
}

void MyMainFrame::DoPlot() {
	fRootEmbeddedCanvas->GetCanvas()->cd();
	// rebin
	TH2D *h2 = new TH2D();
	h2->Add(h2Matrix); 
	h2->RebinX((int)fNumberEntryRebinX->GetNumber()); 
	h2->RebinY((int)fNumberEntryRebinY->GetNumber());
	// zoom
	h2->GetXaxis()->SetRangeUser(fHSlider->GetMinPosition(),
								 fHSlider->GetMaxPosition());
	h2->GetYaxis()->SetRangeUser(MATRIXDIM-fVSlider->GetMaxPosition(),
								 MATRIXDIM-fVSlider->GetMinPosition());
	h2->Draw(fTextEntryDrawOption->GetText());
	fRootEmbeddedCanvas->GetCanvas()->Update();

}

void MyMainFrame::DoZoom() {
	fRootEmbeddedCanvas->GetCanvas()->cd();
	// TH2D *h2 = new TH2D();
	// h2->Add(h2Matrix); 
	h2Matrix->GetXaxis()->SetRangeUser(fHSlider->GetMinPosition(),
									   fHSlider->GetMaxPosition());
	h2Matrix->GetYaxis()->SetRangeUser(MATRIXDIM-fVSlider->GetMaxPosition(),
									   MATRIXDIM-fVSlider->GetMinPosition());
	h2Matrix->Draw(fTextEntryDrawOption->GetText());
	fRootEmbeddedCanvas->GetCanvas()->Update();
}

void MyMainFrame::DoRezoom() {
	stringstream stringValue;
    stringValue << fTextEntryBorder->GetText();

    double width = 200; 
    stringValue >> width; 

	if(width > 10000) width = 10000; 
	if(width < 200) width = 200;
	// adjust the length of the slider
	double hMidPoint = (fHSlider->GetMinPosition()+fHSlider->GetMaxPosition())/2.0; 
	fHSlider->SetPosition(hMidPoint-width/2.0, hMidPoint+width/2.0);
	double vMidPoint = (fVSlider->GetMaxPosition()+fVSlider->GetMinPosition())/2.0;
	fVSlider->SetPosition(vMidPoint-width/2.0, vMidPoint+width/2.0); 

	// plot the matrix
	fRootEmbeddedCanvas->GetCanvas()->cd();	
	h2Matrix->GetXaxis()->SetRangeUser(fHSlider->GetMinPosition(),
									   fHSlider->GetMaxPosition());
	h2Matrix->GetYaxis()->SetRangeUser(MATRIXDIM-fVSlider->GetMaxPosition(),
									   MATRIXDIM-fVSlider->GetMinPosition());
	h2Matrix->Draw(fTextEntryDrawOption->GetText());
	fRootEmbeddedCanvas->GetCanvas()->Update();	
}

void MyMainFrame::DoUnzoom() {
	// adjust the length of the slider
	fHSlider->SetPosition(0, MATRIXDIM); 
	fVSlider->SetPosition(0, MATRIXDIM); 

	// plot the matrix
	fRootEmbeddedCanvas->GetCanvas()->cd();	
	h2Matrix->GetXaxis()->SetRangeUser(fHSlider->GetMinPosition(),
									   fHSlider->GetMaxPosition());
	h2Matrix->GetYaxis()->SetRangeUser(MATRIXDIM-fVSlider->GetMaxPosition(),
									   MATRIXDIM-fVSlider->GetMinPosition());
	h2Matrix->Draw(fTextEntryDrawOption->GetText());
	fRootEmbeddedCanvas->GetCanvas()->Update();	

}

MyMainFrame::~MyMainFrame() {
	fMainFrame1300->Cleanup(); 
	delete fMainFrame1300; 
}

MyMainFrame::MyMainFrame(TFile *inroot)
{
	myroot = inroot;
	
	// main frame
	fMainFrame1300 = new TGMainFrame(gClient->GetRoot(),10,10,kMainFrame | kVerticalFrame);
	fMainFrame1300->SetName("fMainFrame1300");
	fMainFrame1300->SetLayoutBroken(kTRUE);
	// fMainFrame1300->Resize(1000, 800); 

    // // composite frame                                                                                          
    // fMainFrame1332 = new TGCompositeFrame(fMainFrame1300,
    //                                       800, 800,
    //                                       kVerticalFrame | kLHintsExpandX | kLHintsExpandY );
    // fMainFrame1332->SetName("fMainFrame1332");
    // fMainFrame1332->SetLayoutBroken(kTRUE);

	
	// embedded canvas
	fRootEmbeddedCanvas = new TRootEmbeddedCanvas(0,fMainFrame1300,
												  520, 520, 
												  kSunkenFrame);
	fRootEmbeddedCanvas->SetName("fRootEmbeddedCanvas");
	wfRootEmbeddedCanvas = fRootEmbeddedCanvas->GetCanvasWindowId();
	c123 = new TCanvas("c123", 10, 10, wfRootEmbeddedCanvas);
	fRootEmbeddedCanvas->AdoptCanvas(c123);
	fMainFrame1300->AddFrame(fRootEmbeddedCanvas, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fRootEmbeddedCanvas->MoveResize(192,8,520,520);

	// slider to zoom in/out the matrix
	fHSlider = new TGDoubleHSlider(fMainFrame1300,528,kSlider1 | kScaleBoth,-1,kHorizontalFrame);
	fHSlider->SetName("fHSlider");
	fHSlider->SetRange(0,MATRIXDIM);
	fHSlider->SetPosition(0, 2000);
	fMainFrame1300->AddFrame(fHSlider, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fHSlider->MoveResize(192,536,528,24);
	fHSlider->Connect("PositionChanged()", "MyMainFrame", this, "DoZoom()"); 
	fVSlider = new TGDoubleVSlider(fMainFrame1300,520,kSlider1 | kScaleBoth,-1,kVerticalFrame);
	fVSlider->SetName("fVSlider");
	fVSlider->SetRange(0,MATRIXDIM);
	fVSlider->SetPosition(0, 2000);
	fMainFrame1300->AddFrame(fVSlider, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fVSlider->MoveResize(160,8,24,520);
	fVSlider->Connect("PositionChanged()", "MyMainFrame", this, "DoZoom()"); 

	ULong_t ucolor;        // will reflect user color changes
	gClient->GetColorByName("#ffffff",ucolor);

	// combo box
	// select a matrix
	fComboBoxLoad = new TGComboBox(fMainFrame1300,-1,kHorizontalFrame | kSunkenFrame | kOwnBackground);
	fComboBoxLoad->SetName("fComboBoxLoad");
	int total = 0;
    TKey *key;
    TIter next((TList *)inroot->GetListOfKeys());
    while ((bool)(key = (TKey *)next())) {
        TClass *cl = gROOT->GetClass(key->GetClassName());
        if(cl->InheritsFrom("TH2D")) {
            TH2D *h = (TH2D*)key->ReadObj();
            printf("Matrix found: %s \n", h->GetName());
            fComboBoxLoad->AddEntry(h->GetName(), total++);
        }
    }
	// fComboBoxLoad->AddEntry("Entry 1 ",0);
	// fComboBoxLoad->AddEntry("Entry 2 ",1);
	// fComboBoxLoad->AddEntry("Entry 3 ",2);
	// fComboBoxLoad->AddEntry("Entry 4 ",3);
	// fComboBoxLoad->AddEntry("Entry 5 ",4);
	// fComboBoxLoad->AddEntry("Entry 6 ",5);
	// fComboBoxLoad->AddEntry("Entry 7 ",6);
	fComboBoxLoad->Resize(144,25);
	fComboBoxLoad->Select(-1);
	fMainFrame1300->AddFrame(fComboBoxLoad, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fComboBoxLoad->MoveResize(8,8,144,25);
	fComboBoxLoad->Connect("Selected(Int_t)", "MyMainFrame", this, "DoLoad(Int_t)");

	// Rebin the matrix
	fNumberEntryRebinX = new TGNumberEntry(fMainFrame1300, (Double_t) 0,9,-1,
										   TGNumberFormat::kNESInteger,
										   TGNumberFormat::kNEANonNegative,
										   TGNumberFormat::kNELLimitMinMax,
										   1,6);
	fNumberEntryRebinX->SetName("fNumberEntryRebinX");
	fNumberEntryRebinX->SetIntNumber(1); 
	fMainFrame1300->AddFrame(fNumberEntryRebinX, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fNumberEntryRebinX->MoveResize(8,40,88,25);
	fNumberEntryRebinY = new TGNumberEntry(fMainFrame1300, (Double_t) 0,9,-1,
										   TGNumberFormat::kNESInteger,
										   TGNumberFormat::kNEANonNegative,
										   TGNumberFormat::kNELLimitMinMax,
										   1,6);
	fNumberEntryRebinY->SetName("fNumberEntryRebinY");
	fNumberEntryRebinY->SetIntNumber(1); 
	fMainFrame1300->AddFrame(fNumberEntryRebinY, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fNumberEntryRebinY->MoveResize(8,72,88,25);
	// the associated labels
	fLabelRebinX = new TGLabel(fMainFrame1300,"RebinX");
	fLabelRebinX->SetTextJustify(36);
	fLabelRebinX->SetMargins(0,0,0,0);
	fLabelRebinX->SetWrapLength(-1);
	fMainFrame1300->AddFrame(fLabelRebinX, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelRebinX->MoveResize(96,40,57,24);
	fLabelRebinY = new TGLabel(fMainFrame1300,"RebinY");
	fLabelRebinY->SetTextJustify(36);
	fLabelRebinY->SetMargins(0,0,0,0);
	fLabelRebinY->SetWrapLength(-1);
	fMainFrame1300->AddFrame(fLabelRebinY, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fLabelRebinY->MoveResize(96,72,57,24);

	// button: [Plot]
	fTextButtonPlot = new TGTextButton(fMainFrame1300,"Plot",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonPlot->SetTextJustify(36);
	fTextButtonPlot->SetMargins(0,0,0,0);
	fTextButtonPlot->SetWrapLength(-1);
	fTextButtonPlot->Resize(144,27);
	fMainFrame1300->AddFrame(fTextButtonPlot, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonPlot->MoveResize(8,104,70,27);
	fTextButtonPlot->Connect("Clicked()", "MyMainFrame", this, "DoPlot()"); 

	fTextEntryDrawOption = new TGTextEntry(fMainFrame1300, "BorderWidth", -1);
	fTextEntryDrawOption->SetMaxLength(6);
	fTextEntryDrawOption->SetAlignment(kTextLeft);
	fTextEntryDrawOption->SetText("");
	fMainFrame1300->AddFrame(fTextEntryDrawOption, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryDrawOption->MoveResize(80, 104, 70, 27); 
	fTextEntryDrawOption->Connect("ReturnPressed()", "MyMainFrame", this, "DoPlot()");
	
	// set the border width of the viewer
	fTextEntryBorder = new TGTextEntry(fMainFrame1300, "BorderWidth", -1);
	fTextEntryBorder->SetMaxLength(6);
	fTextEntryBorder->SetAlignment(kTextLeft);
	fTextEntryBorder->SetText("2000");
	fMainFrame1300->AddFrame(fTextEntryBorder, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextEntryBorder->MoveResize(8, 135, 70, 27);
	fTextEntryBorder->Connect("ReturnPressed()", "MyMainFrame", this, "DoRezoom()");

	// button: [Unzoom]
	fTextButtonUnzoom = new TGTextButton(fMainFrame1300,"Unzoom",-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonUnzoom->SetTextJustify(36);
	fTextButtonUnzoom->SetMargins(0,0,0,0);
	fTextButtonUnzoom->SetWrapLength(-1);
	fTextButtonUnzoom->Resize(144,27);
	fMainFrame1300->AddFrame(fTextButtonUnzoom, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonUnzoom->MoveResize(8,165,144,27);
	fTextButtonUnzoom->Connect("Clicked()", "MyMainFrame", this, "DoUnzoom()"); 

	
	// button: [Exit]
	fTextButtonExit = new TGTextButton(fMainFrame1300,"Exit",
									   "gApplication->Terminate(0)"); //-1,TGTextButton::GetDefaultGC()(),TGTextButton::GetDefaultFontStruct(),kRaisedFrame);
	fTextButtonExit->SetTextJustify(36);
	fTextButtonExit->SetMargins(0,0,0,0);
	fTextButtonExit->SetWrapLength(-1);
	fTextButtonExit->Resize(144,27);
	fMainFrame1300->AddFrame(fTextButtonExit, new TGLayoutHints(kLHintsLeft | kLHintsTop,2,2,2,2));
	fTextButtonExit->MoveResize(8,536,144,27);

	fMainFrame1300->SetMWMHints(kMWMDecorAll,
								kMWMFuncAll,
								kMWMInputModeless);
	fMainFrame1300->MapSubwindows();

	fMainFrame1300->Resize(fMainFrame1300->GetDefaultSize());
	fMainFrame1300->MapWindow();
	fMainFrame1300->Resize(746,569);
}  


void MatrixViewer2(const char* fName) {
    gErrorIgnoreLevel = kWarning;
    gStyle->SetOptStat(0000);
	gStyle->SetPalette(55);

    TFile *inroot = new TFile(fName, "READ");
    inroot->ls();

    new MyMainFrame(inroot);
}
