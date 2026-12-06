#include "BarcodeText.h"

namespace Upp {

namespace {

WString MakeTextRow(int tot, const Function<void(Vector<wchar>&)>& fill)
{
	Vector<wchar> row(tot, 0x0020);
	fill(row);
	WStringBuffer wb;
	wb.Reserve(tot);
	for(wchar ch : row)
		wb.Cat(ch);
	return WString(wb);
}

void PutText(Vector<wchar>& row, int pos, const String& s)
{
	WString ws = ToUtf32(s);
	for(int i = 0; i < ws.GetCount(); i++) {
		int x = pos + i;
		if(x >= 0 && x < row.GetCount())
			row[x] = ws[i];
	}
}

}

BarcodeTextStyle::BarcodeTextStyle()
: height(4)
, quietzone(11)
, invert(false)
, showtext(true)
, showheader(true)
, eol("\n")
{
}

Size GetBarcodeTextSize(const Barcode& bc, const BarcodeTextStyle& style)
{
	if(!bc.IsValid())
		return Size(0, 0);

	Vector<byte> bars = bc.GetBars();
	int qz  = clamp(style.quietzone, 10, 32);
	int tot = qz + bars.GetCount() + qz;
	int cy  = clamp(style.height, 1, 64);

	if(style.showtext) {
		if(style.showheader && bc.GetSymbology() == Barcode::Symbology::Isbn)
			cy++;
		cy++;
	}
	else
	if(bc.GetSymbology() != Barcode::Symbology::Code128)
		cy++;

	return Size(tot, cy);
}

Vector<WString> BarcodeToWLines(const Barcode& bc, const BarcodeTextStyle& style)
{
	Vector<WString> out;
	if(!bc.IsValid())
		return out;

	Vector<byte> bars = bc.GetBars();
	int qz  = clamp(style.quietzone, 10, 32);
	int tot = qz + bars.GetCount() + qz;
	int h   = clamp(style.height, 1, 64);

	wchar fg = style.invert ? 0x0020 : 0x2588;
	wchar bg = style.invert ? 0x2588 : 0x0020;

	bool isbn = bc.GetSymbology() == Barcode::Symbology::Isbn;
	bool ean  = isbn || bc.GetSymbology() == Barcode::Symbology::Ean13;

	if(style.showtext && style.showheader && isbn) {
		String hdr = "ISBN " + bc.GetIsbn13(true);
		out.Add(MakeTextRow(tot, [&](Vector<wchar>& row) {
			PutText(row, qz + 47 - hdr.GetCount() / 2, hdr);
		}));
	}

	WStringBuffer barline;
	barline.Reserve(tot);
	for(int i = 0; i < qz; i++)
		barline.Cat(bg);
	for(byte b : bars)
		barline.Cat((b & 1) ? fg : bg);
	for(int i = 0; i < qz; i++)
		barline.Cat(bg);

	WString rowstr(barline);
	for(int y = 0; y < h; y++)
		out.Add(rowstr);

	if(style.showtext) {
		out.Add(MakeTextRow(tot, [&](Vector<wchar>& row) {
			if(!ean) {
				String txt = bc.GetCode();
				PutText(row, (tot - txt.GetCount()) / 2, txt);
				return;
			}
			String code = bc.GetCode();
			String add  = bc.GetAddon();
			PutText(row, qz - 2, code.Left(1));
			for(int i = 0; i < 6; i++)
				PutText(row, qz + 3 + i * 7 + 3, code.Mid(1 + i, 1));
			for(int i = 0; i < 6; i++)
				PutText(row, qz + 50 + i * 7 + 3, code.Mid(7 + i, 1));
			if(!add.IsEmpty()) {
				int addw = add.GetCount() == 2 ? 20 : 47;
				PutText(row, qz + 95 + 9 + (addw - add.GetCount()) / 2, add);
			}
		}));
	}
	else
	if(ean) {
		wchar gfg = style.invert ? 0x2584 : 0x2580;
		WStringBuffer gb;
		gb.Reserve(tot);
		for(int i = 0; i < qz; i++)
			gb.Cat(bg);
		for(byte b : bars)
			gb.Cat((b & 2) ? gfg : bg);
		for(int i = 0; i < qz; i++)
			gb.Cat(bg);
		out.Add(WString(gb));
	}

	return out;
}

Vector<String> BarcodeToLines(const Barcode& bc, const BarcodeTextStyle& style)
{
	Vector<WString> wln = BarcodeToWLines(bc, style);
	Vector<String> out;
	out.Reserve(wln.GetCount());
	for(const WString& wl : wln)
		out.Add(ToUtf8(wl));
	return out;
}

WString BarcodeToWText(const Barcode& bc, const BarcodeTextStyle& style)
{
	Vector<WString> wln = BarcodeToWLines(bc, style);
	if(wln.IsEmpty())
		return WString::GetVoid();

	WString eol = ToUtf32(style.eol);
	WStringBuffer wb;
	for(int i = 0; i < wln.GetCount(); i++) {
		if(i > 0)
			wb.Cat(eol);
		wb.Cat(wln[i]);
	}
	return WString(wb);
}

String BarcodeToText(const Barcode& bc, const BarcodeTextStyle& style)
{
	WString wt = BarcodeToWText(bc, style);
	return IsNull(wt) ? String::GetVoid() : ToUtf8(wt);
}

bool WriteBarcodeText(Stream& out, const Barcode& bc, const BarcodeTextStyle& style)
{
	if(!bc.IsValid() || out.IsError())
		return false;

	Vector<WString> wln = BarcodeToWLines(bc, style);
	if(wln.IsEmpty())
		return false;

	for(const WString& wl : wln) {
		out.Put(ToUtf8(wl));
		out.Put(style.eol);
	}
	out.Flush();
	return !out.IsError();
}

WString BarcodeToWText(const String& data, Barcode::Symbology sym,
                       const BarcodeTextStyle& style, const String& addon)
{
	Barcode bc;
	return bc.Encode(data, sym, addon) ? BarcodeToWText(bc, style) : WString::GetVoid();
}

String BarcodeToText(const String& data, Barcode::Symbology sym,
                     const BarcodeTextStyle& style, const String& addon)
{
	Barcode bc;
	return bc.Encode(data, sym, addon) ? BarcodeToText(bc, style) : String::GetVoid();
}

}