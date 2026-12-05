#ifndef _BarcodeGenerator_BarcodeGen_h_
#define _BarcodeGenerator_BarcodeGen_h_

#include <CtrlLib/CtrlLib.h>
#include <BarcodeDraw/BarcodeDraw.h>

namespace Upp {

#define LAYOUTFILE <examples/BarcodeGenerator/BarcodeGenerator.lay>
#include <CtrlCore/lay.h>

class BarcodeGenWindow : public WithBarcodeGenLayout<TopWindow> {
	Barcode        bc;
	Barcode::Style style;
	FileSel        fs;
	bool           valid   = false;
	bool           syncing = false;

	String         lastisbn;
	String         lastean;
	String         lastc128;
	String         lastaddon;

	Barcode::Symbology GetSymbology() const;
	void               UpdateControls();
	void               SyncPartsFromIsbn();
	void               SyncStyle();
	void               UpdatePreview();
	void               UpdateStatus();
	void               OnSymbologyChanged();
	void               OnDataChanged();
	void               OnPartsChanged();
	void               IncrementTitle();
	int                GetExportPx() const;
	Barcode::Style     GetSvgStyle() const;
	String             GetBaseFileName() const;
	void               FlashButton(Button& btn, const char* done, const char* orig, int id);

    void               SetStatus(const String& text, Color ink = SColorDisabled());
	void               SetIsbnStatus(const char* fmt, const String& add);
	
	void               CopyPng();
	void               CopySvg();
	void               SavePng();
	void               SaveSvg();
	void               ShowAbout();

public:
	BarcodeGenWindow();

	Size GetMinSize() const override;
	void Layout() override;
};

}

#endif