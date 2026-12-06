#ifndef _Upp_BarcodeText_h_
#define _Upp_BarcodeText_h_

#include <Barcode/Barcode.h>

namespace Upp {

struct BarcodeTextStyle {
	int    height;
	int    quietzone;
	bool   invert;
	bool   showtext;
	bool   showheader;
	String eol;
	
	BarcodeTextStyle();
};

Size            GetBarcodeTextSize(const Barcode& bc, const BarcodeTextStyle& style = BarcodeTextStyle());

Vector<WString> BarcodeToWLines(const Barcode& bc, const BarcodeTextStyle& style = BarcodeTextStyle());
Vector<String>  BarcodeToLines(const Barcode& bc, const BarcodeTextStyle& style = BarcodeTextStyle());

WString         BarcodeToWText(const Barcode& bc, const BarcodeTextStyle& style = BarcodeTextStyle());
String          BarcodeToText(const Barcode& bc, const BarcodeTextStyle& style = BarcodeTextStyle());

bool            WriteBarcodeText(Stream& out, const Barcode& bc, const BarcodeTextStyle& style = BarcodeTextStyle());

WString         BarcodeToWText(const String& data, Barcode::Symbology sym = Barcode::Symbology::Code128,
                               const BarcodeTextStyle& style = BarcodeTextStyle(), const String& addon = String());
String          BarcodeToText(const String& data, Barcode::Symbology sym = Barcode::Symbology::Code128,
                              const BarcodeTextStyle& style = BarcodeTextStyle(), const String& addon = String());

}

#endif