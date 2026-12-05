#ifndef _BarcodeDraw_BarcodeDraw_h_
#define _BarcodeDraw_BarcodeDraw_h_

#include <Barcode/Barcode.h>
#include <Draw/Draw.h>

namespace Upp {

void   PaintBarcode(Draw& w, const Rect& r, const Barcode& bc, const Barcode::Style& style = Barcode::Style(), Font font = Null);
void   PaintBarcode(Draw& w, int x, int y, int cx, int cy, const Barcode& bc, const Barcode::Style& style = Barcode::Style(), Font font = Null);

Image  BarcodeToImage(const Barcode& bc, Size sz, const Barcode::Style& style = Barcode::Style(), Font font = Null);
Image  BarcodeToImage(const Barcode& bc, int pxwidth = 600, const Barcode::Style& style = Barcode::Style(), Font font = Null);

bool   BarcodeToPng(Stream& out, const Barcode& bc, int pxwidth = 600, const Barcode::Style& style = Barcode::Style(), Font font = Null);
String BarcodeToPng(const Barcode& bc, int pxwidth = 600, const Barcode::Style& style = Barcode::Style(), Font font = Null);
}

#endif