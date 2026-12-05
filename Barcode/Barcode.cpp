#include "Barcode.h"

namespace Upp {

namespace {

const byte EanL[10] = {
	0b0001101, 0b0011001, 0b0010011, 0b0111101, 0b0100011,
	0b0110001, 0b0101111, 0b0111011, 0b0110111, 0b0001011
};

const byte EanParity13[10] = {
	0b000000, 0b001011, 0b001101, 0b001110, 0b010011,
	0b011001, 0b011100, 0b010101, 0b010110, 0b011010
};

const byte EanParity5[10] = {
	0b11000, 0b10100, 0b10010, 0b10001, 0b01100,
	0b00110, 0b00011, 0b01010, 0b01001, 0b00101
};

const char* const Code128Pat[107] = {
	"212222", "222122", "222221", "121223", "121322", "131222", "122213", "122312",
	"132212", "221213", "221312", "231212", "112232", "122132", "122231", "113222",
	"123122", "123221", "223211", "221132", "221231", "213212", "223112", "312131",
	"311222", "321122", "321221", "312212", "322112", "322211", "212123", "212321",
	"232121", "111323", "131123", "131321", "112313", "132113", "132311", "211313",
	"231113", "231311", "112133", "112331", "132131", "113123", "113321", "133121",
	"313121", "211331", "231131", "213113", "213311", "213131", "311123", "311321",
	"331121", "312113", "312311", "332111", "314111", "221411", "431111", "111224",
	"111422", "121124", "121421", "141122", "141221", "112214", "112412", "122114",
	"122411", "142112", "142211", "241211", "221114", "413111", "241112", "134111",
	"111242", "121142", "121241", "114212", "124112", "124211", "411212", "421112",
	"421211", "212141", "214121", "412121", "111143", "111341", "131141", "114113",
	"114311", "411113", "411311", "113141", "114131", "311141", "411131", "211412",
	"211214", "211232", "2331112"
};

byte EncodeEanDigit(int dig, char mode)
{
	byte l = EanL[dig];
	if(mode == 'L')
		return l;

	byte r = (~l) & 0x7f;
	if(mode == 'R')
		return r;

	byte g = 0;
	for(int i = 0; i < 7; i++)
		if(r & (1 << i))
			g |= 1 << (6 - i);

	return g;
}

void AppendBits(Vector<byte>& mod, dword bits, int count)
{
	for(int i = count - 1; i >= 0; i--)
		mod.Add((bits >> i) & 1);
}

void AppendCode128Symbol(Vector<byte>& mod, int sym)
{
	const char* pat = Code128Pat[sym];
	for(int i = 0; pat[i]; i++) {
		byte bar = (i & 1) == 0 ? 1 : 0;
		int len = pat[i] - '0';
		for(int k = 0; k < len; k++)
			mod.Add(bar);
	}
}

int CountDigitRun(const String& s, int pos)
{
	int n = 0;
	while(pos + n < s.GetCount() && IsDigit((byte)s[pos + n]))
		n++;

	return n;
}

bool IsValidAddon(const String& a)
{
	if(a.IsEmpty())
		return true;

	if(a.GetCount() != 2 && a.GetCount() != 5)
		return false;

	for(int i = 0; i < a.GetCount(); i++)
		if(!IsDigit((byte)a[i]))
			return false;

	return true;
}

bool ExtractIsbnFormatted(const String& raw, String& out)
{
	Vector<String> pts = Split(raw, [](int c) { return c == '-' || c == ' ' ? 1 : 0; });
	if(pts.GetCount() != 4 && pts.GetCount() != 5)
		return false;

	int tot = 0;
	for(int i = 0; i < pts.GetCount(); i++) {
		const String& p = pts[i];
		if(p.IsEmpty())
			return false;
		for(int j = 0; j < p.GetCount(); j++) {
			int c = (byte)p[j];
			bool last = (i == pts.GetCount() - 1 && j == p.GetCount() - 1);
			if(!IsDigit(c) && !(last && (c == 'X' || c == 'x')))
				return false;
		}
		tot += p.GetCount();
	}

	if((pts.GetCount() == 4 && tot != 10) || (pts.GetCount() == 5 && tot != 13))
		return false;

	out = Join(pts, "-");
	return true;
}

void BuildEan13Bars(const String& d13, const String& add, Vector<byte>& guard3,
                    Vector<byte>& guard5, Vector<byte>& left, Vector<byte>& right,
                    Vector<byte>& addbars)
{
	int d0 = d13[0] - '0';
	byte par = EanParity13[d0];

	for(int i = 0; i < 6; i++) {
		char mode = (par & (1 << (5 - i))) ? 'G' : 'L';
		AppendBits(left, EncodeEanDigit(d13[1 + i] - '0', mode), 7);
	}
	for(int i = 0; i < 6; i++)
		AppendBits(right, EncodeEanDigit(d13[7 + i] - '0', 'R'), 7);

	AppendBits(guard3, 0b101, 3);
	AppendBits(guard5, 0b01010, 5);

	if(add.GetCount() == 2) {
		AppendBits(addbars, 0b1011, 4);
		int val = StrInt(add) % 4;
		for(int i = 0; i < 2; i++) {
			if(i > 0)
				AppendBits(addbars, 0b01, 2);
			char mode = (val & (1 << (1 - i))) ? 'G' : 'L';
			AppendBits(addbars, EncodeEanDigit(add[i] - '0', mode), 7);
		}
	}
	else
	if(add.GetCount() == 5) {
		AppendBits(addbars, 0b1011, 4);
		int sum = ((add[0] - '0') + (add[2] - '0') + (add[4] - '0')) * 3 +
		          ((add[1] - '0') + (add[3] - '0')) * 9;
		byte apar = EanParity5[sum % 10];
		for(int i = 0; i < 5; i++) {
			if(i > 0)
				AppendBits(addbars, 0b01, 2);
			char mode = (apar & (1 << (4 - i))) ? 'G' : 'L';
			AppendBits(addbars, EncodeEanDigit(add[i] - '0', mode), 7);
		}
	}
}

void BuildCode128Bars(const String& text, Vector<byte>& bars)
{
	Vector<int> syms;
	int n = text.GetCount();
	int i = 0;
	char set = 'B';

	int initdig = CountDigitRun(text, 0);
	if((initdig == 2 && n == 2) || initdig >= 4) {
		set = 'C';
		syms.Add(105);
	}
	else
	if((byte)text[0] < 32) {
		set = 'A';
		syms.Add(103);
	}
	else
		syms.Add(104);

	while(i < n) {
		if(set == 'C') {
			if(CountDigitRun(text, i) >= 2) {
				syms.Add((text[i] - '0') * 10 + (text[i + 1] - '0'));
				i += 2;
				continue;
			}
			if((byte)text[i] < 32) {
				set = 'A';
				syms.Add(101);
			}
			else {
				set = 'B';
				syms.Add(100);
			}
		}

		int dig = CountDigitRun(text, i);
		if(dig >= 6 || (dig >= 4 && i + dig == n)) {
			if(dig & 1) {
				int c = (byte)text[i++];
				syms.Add(set == 'A' ? (c < 32 ? c + 64 : c - 32) : c - 32);
			}
			set = 'C';
			syms.Add(99);
			continue;
		}

		int c = (byte)text[i];
		if(set == 'B') {
			if(c < 32) {
				if(i + 1 < n && (byte)text[i + 1] < 32) {
					set = 'A';
					syms.Add(101);
				}
				else {
					syms.Add(98);
					syms.Add(c + 64);
					i++;
				}
			}
			else {
				syms.Add(c - 32);
				i++;
			}
		}
		else {
			if(c >= 96) {
				if(i + 1 < n && (byte)text[i + 1] >= 96) {
					set = 'B';
					syms.Add(100);
				}
				else {
					syms.Add(98);
					syms.Add(c - 32);
					i++;
				}
			}
			else {
				syms.Add(c < 32 ? c + 64 : c - 32);
				i++;
			}
		}
	}

	int sum = syms[0];
	for(int j = 1; j < syms.GetCount(); j++)
		sum += j * syms[j];

	syms.Add(sum % 103);
	syms.Add(106);

	for(int j = 0; j < syms.GetCount(); j++)
		AppendCode128Symbol(bars, syms[j]);
}

String SvgColor(Color c)
{
	Color col = Nvl(c, Black());
	return Format("#%02x%02x%02x", col.GetR(), col.GetG(), col.GetB());
}

String SvgFontFamily(const String& raw)
{
	Vector<String> out;
	bool gen = false;

	for(const String& p : Split(raw, ',')) {
		String fn = TrimBoth(p);
		if(fn.GetCount() >= 2 &&
		   ((fn[0] == '\'' && fn.Last() == '\'') || (fn[0] == '"' && fn.Last() == '"')))
			fn = TrimBoth(fn.Mid(1, fn.GetCount() - 2));

		fn.Replace("'", "");
		fn.Replace("\"", "");
		if(fn.IsEmpty())
			continue;

		String low = ToLowerAscii(fn);
		if(findarg(low, "serif", "sans-serif", "monospace", "cursive", "fantasy", "system-ui") >= 0) {
			out.Add(low);
			gen = true;
		}
		else
			out.Add("\"" + fn + "\"");
	}

	if(out.IsEmpty())
		return "monospace";
	if(!gen)
		out.Add("monospace");
	return Join(out, ", ");
}

void WriteBarRuns(Stream& out, const Vector<byte>& mod, double xoff, double y, double h, Color ink)
{
	String fill = SvgColor(ink);
	int i = 0;
	while(i < mod.GetCount()) {
		if(!mod[i]) {
			i++;
			continue;
		}
		int j = i + 1;
		while(j < mod.GetCount() && mod[j])
			j++;
		out << XmlTag("rect")
		       ("x", Format("%.2f", xoff + i))
		       ("y", Format("%.2f", y))
		       ("width", j - i)
		       ("height", Format("%.2f", h))
		       ("fill", fill)()
		    << '\n';
		i = j;
	}
}

}

Barcode::Style::Style()
: ink(Black())
, paper(White())
, fontface("monospace")
, transparent(false)
, showtext(true)
, showheader(true)
, quietzone(11)
, modulesize(3)
, pixelsize(0)
{
}

void Barcode::Clear()
{
	symbology = Symbology::Code128;
	code.Clear();
	formatted.Clear();
	addon.Clear();
}

String Barcode::NormalizeIsbn(const String& s)
{
	const char* p = ~s;
	while(*p == ' ' || *p == '\t')
		p++;

	if(ToUpperAscii(p[0]) == 'I' && ToUpperAscii(p[1]) == 'S' && ToUpperAscii(p[2]) == 'B' &&
	   ToUpperAscii(p[3]) == 'N') {
		p += 4;
		while(*p == ' ' || *p == '\t' || *p == '-' || *p == ':')
			p++;
		if(p[0] == '1' && (p[1] == '0' || p[1] == '3') &&
		   (p[2] == ' ' || p[2] == '\t' || p[2] == '-' || p[2] == ':')) {
			p += 2;
			while(*p == ' ' || *p == '\t' || *p == '-' || *p == ':')
				p++;
		}
	}

	String out;
	for(; *p; p++) {
		int c = (byte)*p;
		if(IsDigit(c))
			out.Cat(c);
		else
		if((c == 'X' || c == 'x') && out.GetCount() == 9)
			out.Cat('X');
		else
		if(c != '-' && c != ' ' && c != '\t')
			return String();
	}

	return out;
}

int Barcode::CalcCheckDigit10(const String& d9)
{
	if(d9.GetCount() < 9)
		return -1;

	int sum = 0;
	for(int i = 0; i < 9; i++) {
		if(!IsDigit((byte)d9[i]))
			return -1;
		sum += (d9[i] - '0') * (10 - i);
	}

	return (11 - (sum % 11)) % 11;
}

int Barcode::CalcCheckDigit13(const String& d12)
{
	if(d12.GetCount() < 12)
		return -1;

	int sum = 0;
	for(int i = 0; i < 12; i++) {
		if(!IsDigit((byte)d12[i]))
			return -1;
		sum += (d12[i] - '0') * (i & 1 ? 3 : 1);
	}

	return (10 - (sum % 10)) % 10;
}

bool Barcode::IsValidEan13(const String& s)
{
	if(s.GetCount() != 13)
		return false;

	int chk = CalcCheckDigit13(s);

	return chk >= 0 && chk == (s[12] - '0');
}

bool Barcode::IsValidIsbn10(const String& s)
{
	String n = NormalizeIsbn(s);
	if(n.GetCount() != 10)
		return false;

	int chk = CalcCheckDigit10(n);
	int exp = n[9] == 'X' ? 10 : n[9] - '0';

	return chk >= 0 && chk == exp;
}

bool Barcode::IsValidIsbn13(const String& s)
{
	String n = NormalizeIsbn(s);
	if(n.GetCount() != 13)
		return false;

	if(!n.StartsWith("978") && !n.StartsWith("979"))
		return false;

	return IsValidEan13(n);
}

bool Barcode::IsValidIsbn(const String& s)
{
	return IsValidIsbn13(s) || IsValidIsbn10(s);
}

bool Barcode::EncodeEan13(const String& digits, const String& add)
{
	Clear();
	if(!IsValidAddon(add))
		return false;

	String d;
	for(int i = 0; i < digits.GetCount(); i++) {
		int c = (byte)digits[i];
		if(IsDigit(c))
			d.Cat(c);
		else
		if(c != '-' && c != ' ' && c != '\t')
			return false;
	}

	if(d.GetCount() == 12) {
		int chk = CalcCheckDigit13(d);
		d.Cat(char('0' + chk));
	}
	else
	if(d.GetCount() != 13 || !IsValidEan13(d))
		return false;

	symbology = Symbology::Ean13;
	code = d;
	formatted = d;
	addon = add;

	return true;
}

bool Barcode::EncodeIsbn(const String& isbn, const String& add)
{
	Clear();
	if(!IsValidAddon(add))
		return false;

	String n = NormalizeIsbn(isbn);
	if(n.GetCount() == 13 && IsValidIsbn13(n)) {
		symbology = Symbology::Isbn;
		code = n;
		if(!ExtractIsbnFormatted(isbn, formatted))
			formatted = n;
		addon = add;
		return true;
	}

	if(n.GetCount() == 10 && IsValidIsbn10(n)) {
		String d12 = "978" + n.Left(9);
		int chk = CalcCheckDigit13(d12);
		symbology = Symbology::Isbn;
		code = d12 + String(char('0' + chk), 1);
		String f10;
		if(ExtractIsbnFormatted(isbn, f10)) {
			int sep = f10.ReverseFind('-');
			formatted = "978-" + f10.Left(sep + 1) + String(char('0' + chk), 1);
		}
		else
			formatted = code;
		addon = add;
		return true;
	}

	return false;
}

bool Barcode::EncodeIsbnParts(const String& prefix, const String& group,
                              const String& publisher, const String& title, const String& add)
{
	Clear();
	if((prefix != "978" && prefix != "979") || !IsValidAddon(add))
		return false;

	if(group.IsEmpty() || publisher.IsEmpty() || title.IsEmpty())
		return false;

	String d12 = prefix + group + publisher + title;
	if(d12.GetCount() != 12)
		return false;

	int chk = CalcCheckDigit13(d12);
	if(chk < 0)
		return false;

	char ch = char('0' + chk);
	symbology = Symbology::Isbn;
	code = d12 + String(ch, 1);
	formatted = prefix + "-" + group + "-" + publisher + "-" + title + "-" + String(ch, 1);
	addon = add;

	return true;
}

bool Barcode::EncodeCode128(const String& text)
{
	Clear();
	if(text.IsEmpty() || text.GetCount() > 128)
		return false;

	for(int i = 0; i < text.GetCount(); i++)
		if((byte)text[i] > 127)
			return false;

	symbology = Symbology::Code128;
	code = text;
	formatted = text;

	return true;
}

bool Barcode::Encode(const String& data, Symbology sym, const String& add)
{
	switch(sym) {
	case Symbology::Ean13:
		return EncodeEan13(data, add);
	case Symbology::Isbn:
		return EncodeIsbn(data, add);
	case Symbology::Code128:
		return add.IsEmpty() && EncodeCode128(data);
	}
	return false;
}

String Barcode::GetIsbn13(bool hyphenated) const
{
	if(symbology != Symbology::Isbn || !IsValid())
		return String::GetVoid();
	return hyphenated ? formatted : code;
}

String Barcode::GetIsbn10(bool hyphenated) const
{
	if(symbology != Symbology::Isbn || !IsValid() || !code.StartsWith("978"))
		return String::GetVoid();

	String d9 = code.Mid(3, 9);
	int chk = CalcCheckDigit10(d9);
	char ch = chk == 10 ? 'X' : char('0' + chk);

	if(hyphenated && formatted.StartsWith("978-") && formatted.GetCount() == 17) {
		int sep = formatted.ReverseFind('-');
		return formatted.Mid(4, sep - 3) + String(ch, 1);
	}

	return d9 + String(ch, 1);
}

Sizef Barcode::GetModuleSize(const Style& style) const
{
	int qz = clamp(style.quietzone, 10, 32);
	if(symbology == Symbology::Code128) {
		Vector<byte> bars;
		if(IsValid())
			BuildCode128Bars(code, bars);
		double w = qz + max(11, bars.GetCount()) + qz;
		double h = 3.0 + 48.0 + (style.showtext ? 10.5 : 3.0);
		return Sizef(w, h);
	}

	int addw = addon.GetCount() == 2 ? 9 + 20 : addon.GetCount() == 5 ? 9 + 47 : 0;
	double w = qz + 95 + addw + qz;
	bool hdr = symbology == Symbology::Isbn && style.showheader;
	double h = (hdr ? 11.0 : 3.0) + 52.0 + (style.showtext ? 9.5 : 3.0);
	return Sizef(w, h);
}

bool Barcode::WriteSvg(Stream& out, const Style& style) const
{
	if(!IsValid() || out.IsError())
		return false;

	int qz = clamp(style.quietzone, 10, 32);
	Sizef msz = GetModuleSize(style);

	int pxw, pxh;
	if(style.pixelsize > 0) {
		pxw = clamp(style.pixelsize, 1, 16384);
		pxh = max(1, (int)round(pxw * msz.cy / msz.cx));
	}
	else {
		int m = clamp(style.modulesize, 1, 64);
		pxw = (int)round(msz.cx * m);
		pxh = (int)round(msz.cy * m);
	}

	out << XmlTag("svg")
	       ("xmlns", "http://www.w3.org/2000/svg")
	       ("width", pxw)
	       ("height", pxh)
	       ("viewBox", Format("0 0 %.2f %.2f", msz.cx, msz.cy))
	       ("shape-rendering", "crispEdges").GetBegin()
	    << '\n';

	if(!style.transparent && !IsNull(style.paper))
		out << XmlTag("rect")
		       ("width", Format("%.2f", msz.cx))
		       ("height", Format("%.2f", msz.cy))
		       ("fill", SvgColor(style.paper))()
		    << '\n';

	String ink = SvgColor(style.ink);
	String fontface = SvgFontFamily(style.fontface);

	if(symbology == Symbology::Code128) {
		Vector<byte> bars;
		BuildCode128Bars(code, bars);
		double top = 3.0;
		double barh = 48.0;
		WriteBarRuns(out, bars, qz, top, barh, style.ink);
		if(style.showtext) {
			out << XmlTag("text")
			       ("x", Format("%.2f", msz.cx * 0.5))
			       ("y", Format("%.2f", top + barh + 8.2))
			       ("font-family", fontface)
			       ("font-size", "8.0")
			       ("letter-spacing", "0.8")
			       ("text-anchor", "middle")
			       ("fill", ink)
			       .Text(code, CHARSET_UTF8)
			    << '\n';
		}
	}
	else {
		bool hdr = symbology == Symbology::Isbn && style.showheader;
		double top = hdr ? 11.0 : 3.0;
		double barh = 52.0;
		double guardh = barh + (style.showtext ? 5.0 : 0.0);

		Vector<byte> guard3, guard5, left, right, addbars;
		BuildEan13Bars(code, addon, guard3, guard5, left, right, addbars);

		WriteBarRuns(out, guard3, qz, top, guardh, style.ink);
		WriteBarRuns(out, left, qz + 3, top, barh, style.ink);
		WriteBarRuns(out, guard5, qz + 45, top, guardh, style.ink);
		WriteBarRuns(out, right, qz + 50, top, barh, style.ink);
		WriteBarRuns(out, guard3, qz + 92, top, guardh, style.ink);

		if(hdr) {
			out << XmlTag("text")
			       ("x", Format("%.2f", qz + 47.5))
			       ("y", "8.20")
			       ("font-family", fontface)
			       ("font-size", "7.2")
			       ("font-weight", "bold")
			       ("text-anchor", "middle")
			       ("fill", ink)
			       .Text("ISBN " + formatted, CHARSET_UTF8)
			    << '\n';
		}

		if(style.showtext) {
			double ty = top + barh + 7.2;
			out << XmlTag("text")
			       ("x", Format("%.2f", qz - 4.2))
			       ("y", Format("%.2f", ty))
			       ("font-family", fontface)
			       ("font-size", "8.2")
			       ("text-anchor", "middle")
			       ("fill", ink)
			       .Text(code.Left(1), CHARSET_UTF8)
			    << '\n';
			out << XmlTag("text")
			       ("x", Format("%.2f", qz + 24.0))
			       ("y", Format("%.2f", ty))
			       ("font-family", fontface)
			       ("font-size", "8.2")
			       ("letter-spacing", "1.1")
			       ("text-anchor", "middle")
			       ("fill", ink)
			       .Text(code.Mid(1, 6), CHARSET_UTF8)
			    << '\n';
			out << XmlTag("text")
			       ("x", Format("%.2f", qz + 71.0))
			       ("y", Format("%.2f", ty))
			       ("font-family", fontface)
			       ("font-size", "8.2")
			       ("letter-spacing", "1.1")
			       ("text-anchor", "middle")
			       ("fill", ink)
			       .Text(code.Mid(7, 6), CHARSET_UTF8)
			    << '\n';
		}

		if(!addbars.IsEmpty()) {
			double ax = qz + 95 + 9;
			double atop = style.showtext ? top + 8.5 : top;
			double abarh = (top + guardh) - atop;
			WriteBarRuns(out, addbars, ax, atop, abarh, style.ink);
			if(style.showtext) {
				out << XmlTag("text")
				       ("x", Format("%.2f", ax + addbars.GetCount() * 0.5))
				       ("y", Format("%.2f", atop - 1.6))
				       ("font-family", fontface)
				       ("font-size", "7.6")
				       ("letter-spacing", "1.0")
				       ("text-anchor", "middle")
				       ("fill", ink)
				       .Text(addon, CHARSET_UTF8)
				    << '\n';
			}
		}
	}

	out << "</svg>\n";
	out.Flush();
	return !out.IsError();
}

String Barcode::ToSvg(const Style& style) const
{
	StringStream ss;
	return WriteSvg(ss, style) ? ss.GetResult() : String::GetVoid();
}

String BarcodeToSvg(const String& data, Barcode::Symbology sym, const Barcode::Style& style,
                    const String& addon)
{
	Barcode bc;
	return bc.Encode(data, sym, addon) ? bc.ToSvg(style) : String::GetVoid();
}

String BarcodeToSvg(const String& data, int pixelsize, Barcode::Symbology sym,
                    const Barcode::Style& style, const String& addon)
{
	Barcode::Style st = style;
	st.pixelsize = pixelsize;
	return BarcodeToSvg(data, sym, st, addon);
}
}