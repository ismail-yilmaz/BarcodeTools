#include "BarcodeDraw.h"
#include <Painter/Painter.h>
#include <plugin/png/png.h>

namespace Upp {

Image BarcodeToImage(const Barcode& bc, Size sz, const Barcode::Style& style, Font font)
{
	if(!bc.IsValid() || sz.cx <= 0 || sz.cy <= 0)
		return Null;

	Size isz(clamp(sz.cx, 1, 16384), clamp(sz.cy, 1, 16384));
	Sizef msz = bc.GetModuleSize(style);

	bool trn = style.transparent || IsNull(style.paper);

	Barcode::Style st = style;
	st.pixelsize = 0;
	st.modulesize = 1;
	st.transparent = true;
	if(!IsNull(font)) {
		String face = font.GetFaceName();
		if(!face.IsEmpty())
			st.fontface = face;
	}
	String svg = bc.ToSvg(st);
	if(IsNull(svg))
		return Null;

	ImagePainter sw(isz, MODE_ANTIALIASED);
	sw.Clear(trn ? RGBAZero() : RGBA(style.paper));

	double sc = min(isz.cx / msz.cx, isz.cy / msz.cy);
	sw.Translate((isz.cx - msz.cx * sc) * 0.5, (isz.cy - msz.cy * sc) * 0.5);
	sw.Scale(sc);
	RenderSVG(sw, ~svg);
	return sw;
}

Image BarcodeToImage(const Barcode& bc, int pxwidth, const Barcode::Style& style, Font font)
{
	if(!bc.IsValid() || pxwidth <= 0)
		return Null;
	int w = clamp(pxwidth, 1, 16384);
	Sizef msz = bc.GetModuleSize(style);
	int h = max(1, (int)round(w * msz.cy / msz.cx));
	return BarcodeToImage(bc, Size(w, h), style, font);
}

Image BarcodeToImage(const String& data, Barcode::Symbology sym, Size sz, const Barcode::Style& style, const String& addon, Font font)
{
	Barcode bc;
	return bc.Encode(data, sym, addon) ? BarcodeToImage(bc, sz, style, font) : Null;
}

Image BarcodeToImage(const String& data, Barcode::Symbology sym, int pxwidth, const Barcode::Style& style, const String& addon, Font font)
{
	Barcode bc;
	return bc.Encode(data, sym, addon) ? BarcodeToImage(bc, pxwidth, style, font) : Null;
}

void PaintBarcode(Draw& w, const Rect& r, const Barcode& bc, const Barcode::Style& style, Font font)
{
	if(Image img = BarcodeToImage(bc, r.GetSize(), style, font); !IsNull(img))
		w.DrawImage(r.left, r.top, img);
}

void PaintBarcode(Draw& w, int x, int y, int cx, int cy, const Barcode& bc, const Barcode::Style& style, Font font)
{
	PaintBarcode(w, RectC(x, y, cx, cy), bc, style, font);
}

bool BarcodeToPng(Stream& out, const Barcode& bc, int pxwidth, const Barcode::Style& style, Font font)
{
	if(pxwidth <= 0 || out.IsError())
		return false;

	Image img = BarcodeToImage(bc, clamp(pxwidth, 32, 16384), style, font);
	if(IsNull(img))
		return false;

	PNGEncoder().Save(out, img);
	out.Flush();
	return !out.IsError();
}

String BarcodeToPng(const Barcode& bc, int pxwidth, const Barcode::Style& style, Font font)
{
	StringStream ss;
	return BarcodeToPng(ss, bc, pxwidth, style, font) ? ss.GetResult() : String::GetVoid();
}

}