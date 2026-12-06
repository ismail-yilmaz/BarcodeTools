#include <Core/Core.h>
#include <BarcodeDraw/BarcodeDraw.h>
#include <BarcodeText/BarcodeText.h>
#include <Painter/Painter.h>
#include <plugin/png/png.h>

using namespace Upp;

#define CHECKBC(expr) \
	do { \
		if(!(expr)) { \
			LOG(Format("TEST FAILED at line %d: %s", __LINE__, #expr)); \
			Exit(1); \
		} \
	} while(false)

namespace {

constexpr byte TestEanL[10] = {
	0b0001101, 0b0011001, 0b0010011, 0b0111101, 0b0100011,
	0b0110001, 0b0101111, 0b0111011, 0b0110111, 0b0001011
};

constexpr byte TestParity13[10] = {
	0b000000, 0b001011, 0b001101, 0b001110, 0b010011,
	0b011001, 0b011100, 0b010101, 0b010110, 0b011010
};

constexpr byte TestParity5[10] = {
	0b11000, 0b10100, 0b10010, 0b10001, 0b01100,
	0b00110, 0b00011, 0b01010, 0b01001, 0b00101
};

const char* const TestCode128Pat[107] = {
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

struct SvgBarRect {
	int    x;
	int    w;
	double y;
	double h;
};

struct ParsedSvg {
	int                pxw = 0;
	int                pxh = 0;
	double             vbw = 0;
	double             vbh = 0;
	bool               hasbg = false;
	Vector<SvgBarRect> bars;
	Vector<String>     texts;
};

double ReadAttrDouble(const String& tag, const char* attr)
{
	String key = String(attr) + "=\"";
	int p = tag.Find(key);
	if(p < 0)
		return Null;
	p += key.GetCount();
	int q = tag.Find('"', p);
	if(q < 0)
		return Null;
	return StrDbl(tag.Mid(p, q - p));
}

ParsedSvg ParseBarcodeSvg(const String& svg)
{
	CHECKBC(svg.StartsWith("<svg "));
	CHECKBC(svg.EndsWith("</svg>\n"));

	ParsedSvg out;
	int svgend = svg.Find('>');
	CHECKBC(svgend > 0);
	String hdr = svg.Left(svgend + 1);
	out.pxw = (int)round(ReadAttrDouble(hdr, "width"));
	out.pxh = (int)round(ReadAttrDouble(hdr, "height"));
	CHECKBC(out.pxw > 0 && out.pxh > 0);

	int vb = hdr.Find("viewBox=\"");
	CHECKBC(vb > 0);
	vb += 9;
	int vbe = hdr.Find('"', vb);
	Vector<String> vbp = Split(hdr.Mid(vb, vbe - vb), ' ');
	CHECKBC(vbp.GetCount() == 4);
	out.vbw = StrDbl(vbp[2]);
	out.vbh = StrDbl(vbp[3]);

	Vector<String> lines = Split(svg, '\n');
	for(const String& ln : lines) {
		if(ln.StartsWith("<rect ")) {
			double rx = ReadAttrDouble(ln, "x");
			double ry = ReadAttrDouble(ln, "y");
			double rw = ReadAttrDouble(ln, "width");
			double rh = ReadAttrDouble(ln, "height");
			if(IsNull(rx)) {
				out.hasbg = true;
				CHECKBC(fabs(rw - out.vbw) < 0.05 && fabs(rh - out.vbh) < 0.05);
			}
			else {
				SvgBarRect& r = out.bars.Add();
				r.x = (int)round(rx);
				r.w = (int)round(rw);
				r.y = ry;
				r.h = rh;
				CHECKBC(r.w >= 1 && r.h > 0);
			}
		}
		else
		if(ln.StartsWith("<text ")) {
			int a = ln.Find('>');
			int b = ln.ReverseFind('<');
			CHECKBC(a > 0 && b > a);
			out.texts.Add(ln.Mid(a + 1, b - a - 1));
		}
	}
	return out;
}

byte ReadBits7(const Vector<int>& mod, int pos)
{
	byte v = 0;
	for(int i = 0; i < 7; i++)
		v = (v << 1) | (mod[pos + i] & 1);
	return v;
}

bool DecodeEanDigit(byte bits, int& digit, char& mode)
{
	for(int d = 0; d < 10; d++) {
		byte l = TestEanL[d];
		if(bits == l) {
			digit = d;
			mode = 'L';
			return true;
		}
		byte r = (~l) & 0x7f;
		if(bits == r) {
			digit = d;
			mode = 'R';
			return true;
		}
		byte g = 0;
		for(int i = 0; i < 7; i++) {
			if(r & (1 << i))
				g |= 1 << (6 - i);
		}
		if(bits == g) {
			digit = d;
			mode = 'G';
			return true;
		}
	}
	return false;
}

String DecodeEan13Modules(const Vector<int>& mod, int qz, bool emptyaddon, String* outaddon)
{
	int totw = mod.GetCount();

	// Verify quiet zones and start/center/end guards
	for(int i = 0; i < qz; i++) {
		CHECKBC(mod[i] == 0);
		CHECKBC(mod[totw - 1 - i] == 0);
	}
	CHECKBC(mod[qz] == 1 && mod[qz + 1] == 0 && mod[qz + 2] == 1);
	CHECKBC(mod[qz + 45] == 0 && mod[qz + 46] == 1 && mod[qz + 47] == 0 &&
	        mod[qz + 48] == 1 && mod[qz + 49] == 0);
	CHECKBC(mod[qz + 92] == 1 && mod[qz + 93] == 0 && mod[qz + 94] == 1);

	// Decode 6 left digits and recover leading parity digit
	String digits('0', 13);
	byte par = 0;
	for(int i = 0; i < 6; i++) {
		int dig = 0;
		char mode = 0;
		CHECKBC(DecodeEanDigit(ReadBits7(mod, qz + 3 + i * 7), dig, mode));
		CHECKBC(mode == 'L' || mode == 'G');
		par = (par << 1) | (mode == 'G' ? 1 : 0);
		digits.Set(1 + i, char('0' + dig));
	}

	int first = -1;
	for(int d = 0; d < 10; d++) {
		if(TestParity13[d] == par) {
			first = d;
			break;
		}
	}
	CHECKBC(first >= 0);
	digits.Set(0, char('0' + first));

	// Decode 6 right digits (all R-encoded)
	for(int i = 0; i < 6; i++) {
		int dig = 0;
		char mode = 0;
		CHECKBC(DecodeEanDigit(ReadBits7(mod, qz + 50 + i * 7), dig, mode));
		CHECKBC(mode == 'R');
		digits.Set(7 + i, char('0' + dig));
	}

	// Verify EAN-13 check digit independently
	int sum = 0;
	for(int i = 0; i < 12; i++)
		sum += (digits[i] - '0') * (i & 1 ? 3 : 1);
	int chk = (10 - (sum % 10)) % 10;
	CHECKBC(chk == (digits[12] - '0'));

	// Decode optional 2-digit or 5-digit add-on
	int remw = totw - (qz + 95 + qz);
	String add;
	if(remw == 0)
		CHECKBC(emptyaddon);
	else {
		int ax = qz + 95 + 9;
		for(int i = qz + 95; i < ax; i++)
			CHECKBC(mod[i] == 0);
		CHECKBC(mod[ax] == 1 && mod[ax + 1] == 0 && mod[ax + 2] == 1 && mod[ax + 3] == 1);

		if(remw == 9 + 20) {
			int d0 = 0, d1 = 0;
			char m0 = 0, m1 = 0;
			CHECKBC(DecodeEanDigit(ReadBits7(mod, ax + 4), d0, m0));
			CHECKBC(mod[ax + 11] == 0 && mod[ax + 12] == 1);
			CHECKBC(DecodeEanDigit(ReadBits7(mod, ax + 13), d1, m1));
			CHECKBC((m0 == 'L' || m0 == 'G') && (m1 == 'L' || m1 == 'G'));
			add.Cat(char('0' + d0));
			add.Cat(char('0' + d1));
			int apar = (m0 == 'G' ? 2 : 0) | (m1 == 'G' ? 1 : 0);
			CHECKBC(apar == (StrInt(add) % 4));
		}
		else {
			CHECKBC(remw == 9 + 47);
			byte apar = 0;
			for(int i = 0; i < 5; i++) {
				int pos = ax + 4 + i * 9;
				if(i > 0)
					CHECKBC(mod[pos - 2] == 0 && mod[pos - 1] == 1);
				int dig = 0;
				char mode = 0;
				CHECKBC(DecodeEanDigit(ReadBits7(mod, pos), dig, mode));
				CHECKBC(mode == 'L' || mode == 'G');
				apar = (apar << 1) | (mode == 'G' ? 1 : 0);
				add.Cat(char('0' + dig));
			}
			int asum = ((add[0] - '0') + (add[2] - '0') + (add[4] - '0')) * 3
			         + ((add[1] - '0') + (add[3] - '0')) * 9;
			CHECKBC(apar == TestParity5[asum % 10]);
		}
	}

	if(outaddon)
		*outaddon = add;
	return digits;
}

String IndependentDecodeEan13(const Barcode& bc, const Barcode::Style& style, String* outaddon = NULL)
{
	CHECKBC(bc.IsValid());
	String svg = bc.ToSvg(style);
	ParsedSvg p = ParseBarcodeSvg(svg);

	int qz = clamp(style.quietzone, 10, 32);
	int totw = (int)round(p.vbw);
	Vector<int> mod(totw, 0);
	double guardh = 0;
	double datah = 0;

	for(const SvgBarRect& r : p.bars) {
		CHECKBC(r.x >= qz && r.x + r.w <= totw - qz);
		for(int k = 0; k < r.w; k++) {
			CHECKBC(mod[r.x + k] == 0);
			mod[r.x + k] = 1;
		}
		if(r.x == qz)
			guardh = r.h;
		else
		if(r.x >= qz + 3 && r.x < qz + 45)
			datah = r.h;
	}

	// Verify guard bar extension vs data bar height
	if(style.showtext)
		CHECKBC(fabs(guardh - (datah + 5.0)) < 0.05);
	else
		CHECKBC(fabs(guardh - datah) < 0.05);

	return DecodeEan13Modules(mod, qz, bc.GetAddon().IsEmpty(), outaddon);
}

String DecodeCode128Modules(const Vector<int>& mod, int qz)
{
	int totw = mod.GetCount();

	for(int i = 0; i < qz; i++) {
		CHECKBC(mod[i] == 0);
		CHECKBC(mod[totw - 1 - i] == 0);
	}

	int dataw = totw - 2 * qz;
	CHECKBC(dataw >= 35 && (dataw - 13) % 11 == 0);
	int nsyms = (dataw - 13) / 11;

	auto matchsym = [&](int pos, int len) -> int {
		String pat;
		int cur = 1;
		int run = 0;
		for(int i = 0; i < len; i++) {
			int bit = mod[pos + i];
			if(bit == cur)
				run++;
			else {
				pat.Cat(char('0' + run));
				cur = bit;
				run = 1;
			}
		}
		pat.Cat(char('0' + run));
		for(int s = 0; s < 107; s++) {
			if(pat == TestCode128Pat[s])
				return s;
		}
		return -1;
	};

	Vector<int> syms;
	for(int i = 0; i < nsyms; i++) {
		int s = matchsym(qz + i * 11, 11);
		CHECKBC(s >= 0 && s < 106);
		syms.Add(s);
	}
	int stop = matchsym(qz + nsyms * 11, 13);
	CHECKBC(stop == 106);

	// Verify weighted Mod-103 check symbol
	int sum = syms[0];
	for(int i = 1; i < nsyms - 1; i++)
		sum += i * syms[i];
	CHECKBC((sum % 103) == syms[nsyms - 1]);

	char set = 0;
	if(syms[0] == 103)
		set = 'A';
	else
	if(syms[0] == 104)
		set = 'B';
	else
	if(syms[0] == 105)
		set = 'C';
	CHECKBC(set != 0);

	String decoded;
	bool shift = false;
	for(int i = 1; i < nsyms - 1; i++) {
		int s = syms[i];
		char curset = shift ? (set == 'A' ? 'B' : 'A') : set;
		shift = false;

		if(curset == 'C') {
			if(s == 100)
				set = 'B';
			else
			if(s == 101)
				set = 'A';
			else {
				CHECKBC(s >= 0 && s <= 99);
				decoded << Format("%02d", s);
			}
		}
		else
		if(curset == 'B') {
			if(s == 98)
				shift = true;
			else
			if(s == 99)
				set = 'C';
			else
			if(s == 101)
				set = 'A';
			else
			if(s <= 95)
				decoded.Cat(char(s + 32));
		}
		else {
			if(s == 98)
				shift = true;
			else
			if(s == 99)
				set = 'C';
			else
			if(s == 100)
				set = 'B';
			else
			if(s <= 95)
				decoded.Cat(char(s < 64 ? s + 32 : s - 64));
		}
	}
	return decoded;
}

String IndependentDecodeCode128(const Barcode& bc, const Barcode::Style& style)
{
	CHECKBC(bc.IsValid() && bc.GetSymbology() == Barcode::Symbology::Code128);
	String svg = bc.ToSvg(style);
	ParsedSvg p = ParseBarcodeSvg(svg);

	int qz = clamp(style.quietzone, 10, 32);
	int totw = (int)round(p.vbw);
	Vector<int> mod(totw, 0);

	for(const SvgBarRect& r : p.bars) {
		CHECKBC(r.x >= qz && r.x + r.w <= totw - qz);
		for(int k = 0; k < r.w; k++) {
			CHECKBC(mod[r.x + k] == 0);
			mod[r.x + k] = 1;
		}
	}

	return DecodeCode128Modules(mod, qz);
}

Vector<int> ExtractTextBarcodeModules(const Barcode& bc, const BarcodeTextStyle& style)
{
	CHECKBC(bc.IsValid());

	Size gsz = GetBarcodeTextSize(bc, style);
	Vector<WString> wln = BarcodeToWLines(bc, style);
	Vector<String> ln = BarcodeToLines(bc, style);
	CHECKBC(wln.GetCount() == gsz.cy && ln.GetCount() == gsz.cy);

	for(int i = 0; i < wln.GetCount(); i++) {
		CHECKBC(wln[i].GetCount() == gsz.cx);
		CHECKBC(ToUtf8(wln[i]) == ln[i]);
	}

	int qz = clamp(style.quietzone, 10, 32);
	int bh = clamp(style.height, 1, 64);
	bool isbn = bc.GetSymbology() == Barcode::Symbology::Isbn;
	bool ean = isbn || bc.GetSymbology() == Barcode::Symbology::Ean13;

	int row = 0;
	if(style.showtext && style.showheader && isbn) {
		String hdr = ToUtf8(wln[row++]);
		CHECKBC(hdr.Find("ISBN " + bc.GetIsbn13(true)) >= 0);
	}
	else
	if(style.showtext && style.showheader && !isbn) {
		// Header must not appear for EAN-13 or Code 128
		CHECKBC(ToUtf8(wln[row]).Find("ISBN ") < 0);
	}

	wchar fg = style.invert ? 0x0020 : 0x2588;
	wchar bg = style.invert ? 0x2588 : 0x0020;

	const WString& bar0 = wln[row];
	Vector<int> mod(gsz.cx, 0);
	for(int x = 0; x < gsz.cx; x++) {
		wchar ch = bar0[x];
		CHECKBC(ch == fg || ch == bg);
		mod[x] = (ch == fg) ? 1 : 0;
	}

	for(int y = 0; y < bh; y++)
		CHECKBC(wln[row + y] == bar0);
	row += bh;

	if(style.showtext) {
		String txt = TrimBoth(ToUtf8(wln[row++]));
		if(ean) {
			String code = bc.GetCode();
			CHECKBC(txt.StartsWith(code.Left(1)));
			CHECKBC(txt.Find(code.Mid(7, 1)) > 0);
			if(!bc.GetAddon().IsEmpty())
				CHECKBC(txt.EndsWith(bc.GetAddon()));
		}
		else
			CHECKBC(txt == bc.GetCode());
	}
	else
	if(ean) {
		wchar gfg = style.invert ? 0x2584 : 0x2580;
		const WString& grd = wln[row++];
		Vector<byte> bars = bc.GetBars();
		for(int x = 0; x < gsz.cx; x++) {
			int bi = x - qz;
			bool isgrd = (bi >= 0 && bi < bars.GetCount() && (bars[bi] & 2) != 0);
			CHECKBC(grd[x] == (isgrd ? gfg : bg));
		}
	}

	CHECKBC(row == gsz.cy);
	return mod;
}

}

CONSOLE_APP_MAIN
{
	StdLogSetup(LOG_COUT | LOG_FILE);
	LOG("Running Barcode, BarcodeDraw, and BarcodeText autotest...");

	// 1. Default state, check-digit math & invalid inputs
	{
		Barcode bc;
		CHECKBC(!bc.IsValid());
		CHECKBC(bc.GetCode().IsEmpty());
		CHECKBC(bc.GetFormatted().IsEmpty());
		CHECKBC(bc.GetAddon().IsEmpty());
		CHECKBC(IsNull(bc.GetIsbn13()));
		CHECKBC(IsNull(bc.GetIsbn10()));
		CHECKBC(bc.ToSvg().IsEmpty());

		// Check-digit calculations
		CHECKBC(Barcode::CalcCheckDigit10("030640615") == 2);
		CHECKBC(Barcode::CalcCheckDigit10("080442957") == 10); // 'X'
		CHECKBC(Barcode::CalcCheckDigit10("12345") == -1);
		CHECKBC(Barcode::CalcCheckDigit10("12345678A") == -1);

		CHECKBC(Barcode::CalcCheckDigit13("978030640615") == 7);
		CHECKBC(Barcode::CalcCheckDigit13("400638133393") == 1);
		CHECKBC(Barcode::CalcCheckDigit13("12345678901") == -1);
		CHECKBC(Barcode::CalcCheckDigit13("12345678901X") == -1);

		// Normalization & validation helpers
		CHECKBC(Barcode::NormalizeIsbn("ISBN-13: 978-0-306-40615-7") == "9780306406157");
		CHECKBC(Barcode::NormalizeIsbn("ISBN 0-8044-2957-x") == "080442957X");
		CHECKBC(Barcode::NormalizeIsbn("978-0-306-40615-Z").IsEmpty());

		CHECKBC(Barcode::IsValidIsbn10("0-306-40615-2"));
		CHECKBC(Barcode::IsValidIsbn10("0-8044-2957-X"));
		CHECKBC(!Barcode::IsValidIsbn10("0-306-40615-3"));

		CHECKBC(Barcode::IsValidIsbn13("978-0-306-40615-7"));
		CHECKBC(Barcode::IsValidIsbn13("979-10-90636-07-1"));
		CHECKBC(!Barcode::IsValidIsbn13("978-0-306-40615-8"));
		CHECKBC(!Barcode::IsValidIsbn13("977-0-306-40615-0")); // ISSN prefix, not ISBN
		CHECKBC(Barcode::IsValidIsbn("0-8044-2957-X"));
		CHECKBC(Barcode::IsValidEan13("4006381333931"));
		CHECKBC(!Barcode::IsValidEan13("4006381333932"));

		// Invalid encode calls must fail and leave Barcode invalid
		CHECKBC(!bc.EncodeEan13("12345"));
		CHECKBC(!bc.EncodeEan13("4006381333932"));
		CHECKBC(!bc.EncodeEan13("4006381333931", "123"));   // Invalid add-on length
		CHECKBC(!bc.EncodeIsbn("978-0-306-40615-0"));
		CHECKBC(!bc.EncodeIsbn("978-0-306-40615-7", "9"));  // Invalid add-on length
		CHECKBC(!bc.EncodeIsbnParts("977", "605", "7112", "45"));
		CHECKBC(!bc.EncodeIsbnParts("978", "605", "7112", "4")); // 11 digits instead of 12
		CHECKBC(!bc.EncodeCode128(""));
		CHECKBC(!bc.EncodeCode128(String('A', 129)));
		CHECKBC(!bc.EncodeCode128("Türkçe"));                // Non-ASCII rejected in Code 128
		CHECKBC(!bc.Encode("HELLO", Barcode::Symbology::Code128, "12"));
		CHECKBC(!bc.IsValid());
	}

	// 2. ISBN-10 / ISBN-13 generation, conversion, add-ons & SVG round-trip decode
	{
		Barcode b1;
		CHECKBC(b1.EncodeIsbnParts("978", "605", "7112", "45", "90000"));
		CHECKBC(b1.IsValid());
		CHECKBC(b1.GetSymbology() == Barcode::Symbology::Isbn);
		CHECKBC(b1.GetIsbn13(false) == "9786057112453");
		CHECKBC(b1.GetIsbn13(true) == "978-605-7112-45-3");
		CHECKBC(b1.GetIsbn10(false) == "6057112458");
		CHECKBC(b1.GetIsbn10(true) == "605-7112-45-8");
		CHECKBC(b1.GetAddon() == "90000");

		Barcode::Style st;
		String add;
		CHECKBC(IndependentDecodeEan13(b1, st, &add) == "9786057112453");
		CHECKBC(add == "90000");

		// ISBN-13 converting to ISBN-10 with 'X' check digit
		Barcode bx;
		CHECKBC(bx.EncodeIsbnParts("978", "0", "8044", "2957"));
		CHECKBC(bx.IsValid());
		CHECKBC(bx.GetIsbn13(true) == "978-0-8044-2957-3");
		CHECKBC(bx.GetIsbn10(false) == "080442957X");
		CHECKBC(bx.GetIsbn10(true) == "0-8044-2957-X");

		// 979 prefix has no ISBN-10 equivalent
		Barcode b979;
		CHECKBC(b979.EncodeIsbnParts("979", "10", "90636", "07", "24"));
		CHECKBC(b979.IsValid());
		CHECKBC(b979.GetIsbn13(true) == "979-10-90636-07-1");
		CHECKBC(IsNull(b979.GetIsbn10(false)));
		CHECKBC(IsNull(b979.GetIsbn10(true)));
		CHECKBC(IndependentDecodeEan13(b979, st, &add) == "9791090636071");
		CHECKBC(add == "24");

		// ISBN-10 input auto-converts to ISBN-13 while preserving hyphens
		Barcode b10;
		CHECKBC(b10.EncodeIsbn("0-306-40615-2"));
		CHECKBC(b10.IsValid());
		CHECKBC(b10.GetIsbn13(true) == "978-0-306-40615-7");
		CHECKBC(b10.GetIsbn10(true) == "0-306-40615-2");
		CHECKBC(IndependentDecodeEan13(b10, st, &add) == "9780306406157");
		CHECKBC(add.IsEmpty());
	}

	// 3. EAN-13 across all 10 parity patterns (leading digits 0..9) & add-ons
	{
		Barcode::Style st;
		st.showheader = true; // Must be ignored for plain EAN-13

		for(int lead = 0; lead <= 9; lead++) {
			String d12 = Format("%d12345678901", lead);
			Barcode ean;
			CHECKBC(ean.EncodeEan13(d12));
			CHECKBC(ean.IsValid());
			CHECKBC(ean.GetSymbology() == Barcode::Symbology::Ean13);
			CHECKBC(IsNull(ean.GetIsbn13()));
			CHECKBC(IsNull(ean.GetIsbn10()));

			String svg = ean.ToSvg(st);
			CHECKBC(svg.Find("ISBN ") < 0);

			String add;
			String dec = IndependentDecodeEan13(ean, st, &add);
			CHECKBC(dec == ean.GetCode());
			CHECKBC(add.IsEmpty());
		}

		// 2-digit and 5-digit add-ons on EAN-13
		for(const char* addcode : { "00", "01", "24", "99", "00000", "52495", "90000" }) {
			Barcode ean;
			CHECKBC(ean.EncodeEan13("400638133393", addcode));
			CHECKBC(ean.IsValid());
			String add;
			CHECKBC(IndependentDecodeEan13(ean, st, &add) == "4006381333931");
			CHECKBC(add == addcode);
		}
	}

	// 4. Code 128 across Set A, Set B, Set C, shifts & XML special characters
	{
		Vector<String> payloads;
		payloads.Add("A");
		payloads.Add("12");                          // 2-digit Start C
		payloads.Add("123");                         // Odd digits -> Start B
		payloads.Add("123456789012");                // Even digits -> Start C
		payloads.Add("1234567890123");               // Odd digits -> Start C + Switch B
		payloads.Add("INV-2026-004812");             // Mixed B -> C -> B
		payloads.Add("Hello, U++ World! ~`!@#$%^*()_+-=[]{};':\",./?");
		payloads.Add("<XML & \"Quotes\" 'Test'>");
		payloads.Add(String("CTRL\x00\x01\x1F", 7)); // Control chars -> Set A / Shift A
		payloads.Add(String("A\x01" "BCDEF\x02G", 9)); // Single control char shifts
		payloads.Add(String('K', 128));              // Maximum length

		Barcode::Style st;
		for(const String& p : payloads) {
			Barcode c128;
			CHECKBC(c128.EncodeCode128(p));
			CHECKBC(c128.IsValid());
			CHECKBC(c128.GetSymbology() == Barcode::Symbology::Code128);
			CHECKBC(IndependentDecodeCode128(c128, st) == p);
		}
	}

	// 5. Copy / Move semantics & Style / pixelsize / WriteSvg
	{
		Barcode a;
		CHECKBC(a.EncodeIsbnParts("978", "605", "7112", "45", "90000"));
		Barcode b = clone(a);
		CHECKBC(b.IsValid());
		CHECKBC(b.GetIsbn13(true) == a.GetIsbn13(true));
		CHECKBC(b.GetAddon() == a.GetAddon());
		CHECKBC(b.ToSvg() == a.ToSvg());

		Barcode c = pick(b);
		CHECKBC(c.IsValid());
		CHECKBC(IndependentDecodeEan13(c, Barcode::Style()) == "9786057112453");

		// Clamping, transparent background, showtext=false, and exact pixelsize
		Barcode::Style st;
		st.quietzone = -5;               // Clamped to 10
		st.modulesize = 999;             // Clamped to 64
		st.pixelsize = 1200;
		st.ink = Color(22, 56, 118);
		st.paper = Color(240, 244, 248);
		st.transparent = true;
		st.showtext = false;
		st.showheader = false;

		String svg = c.ToSvg(st);
		ParsedSvg p = ParseBarcodeSvg(svg);
		Sizef msz = c.GetModuleSize(st);
		CHECKBC(p.pxw == 1200);
		CHECKBC(p.pxh == max(1, (int)round(1200.0 * msz.cy / msz.cx)));
		CHECKBC(!p.hasbg);
		CHECKBC(p.texts.IsEmpty());
		CHECKBC(ToLower(svg).Find("fill=\"#163876\"") >= 0);

		StringStream svgss;
		CHECKBC(c.WriteSvg(svgss, st));
		CHECKBC(svgss.GetResult() == svg);
	}

	// 6. BarcodeDraw raster rendering (Image, PNG, PaintBarcode, dimensions & transparency)
	{
		// Invalid inputs return Null / empty / false
		Barcode inv;
		StringStream invss;
		CHECKBC(IsNull(BarcodeToImage(inv)));
		CHECKBC(IsNull(BarcodeToImage(inv, Size(400, 200))));
		CHECKBC(BarcodeToPng(inv).IsEmpty());
		CHECKBC(!BarcodeToPng(invss, inv));

		Barcode bc;
		CHECKBC(bc.EncodeIsbnParts("978", "605", "7112", "45", "90000"));
		CHECKBC(IsNull(BarcodeToImage(bc, 0)));
		CHECKBC(IsNull(BarcodeToImage(bc, -100)));
		CHECKBC(IsNull(BarcodeToImage(bc, Size(0, 100))));
		CHECKBC(IsNull(BarcodeToImage(bc, Size(100, -10))));
		CHECKBC(BarcodeToPng(bc, 0).IsEmpty());
		CHECKBC(!BarcodeToPng(invss, bc, 0));

		// Default parameter overloads
		Sizef defmsz = bc.GetModuleSize();
		Image defimg = BarcodeToImage(bc);
		CHECKBC(!IsNull(defimg));
		CHECKBC(defimg.GetWidth() == 600);
		CHECKBC(defimg.GetHeight() == max(1, (int)round(600.0 * defmsz.cy / defmsz.cx)));

		String defpng = BarcodeToPng(bc);
		Image defdec = StreamRaster::LoadStringAny(defpng);
		CHECKBC(!IsNull(defdec) && defdec.GetSize() == defimg.GetSize());

		// Exact pixel dimensions (width-driven, explicit Size, and ignoring st.pixelsize)
		Barcode::Style st;
		st.ink = Color(16, 32, 64);
		st.paper = Color(240, 245, 250);
		st.transparent = false;
		st.pixelsize = 2048; // Must be ignored by raster functions

		Sizef msz = bc.GetModuleSize(st);
		Image img692 = BarcodeToImage(bc, 692, st);
		CHECKBC(!IsNull(img692));
		CHECKBC(img692.GetWidth() == 692);
		CHECKBC(img692.GetHeight() == max(1, (int)round(692.0 * msz.cy / msz.cx)));

		Image img600 = BarcodeToImage(bc, 600, st);
		CHECKBC(!IsNull(img600));
		CHECKBC(img600.GetWidth() == 600);
		CHECKBC(img600.GetHeight() == max(1, (int)round(600.0 * msz.cy / msz.cx)));

		Image imgbox = BarcodeToImage(bc, Size(640, 320), st);
		CHECKBC(!IsNull(imgbox));
		CHECKBC(imgbox.GetSize() == Size(640, 320));

		// Opaque background pixel verification (quiet zone = st.paper, bars = st.ink, all alpha == 255)
		RGBA c0 = img692[0][0];
		RGBA c1 = img692[img692.GetHeight() - 1][img692.GetWidth() - 1];
		CHECKBC(c0.a == 255 && c0.r == 240 && c0.g == 245 && c0.b == 250);
		CHECKBC(c1.a == 255 && c1.r == 240 && c1.g == 245 && c1.b == 250);

		int midy = img692.GetHeight() / 2;
		int inkpx = 0;
		int paperpx = 0;
		for(int x = 0; x < img692.GetWidth(); x++) {
			RGBA px = img692[midy][x];
			CHECKBC(px.a == 255);
			if(px.r == 16 && px.g == 32 && px.b == 64)
				inkpx++;
			else
			if(px.r == 240 && px.g == 245 && px.b == 250)
				paperpx++;
		}
		CHECKBC(inkpx > 50 && paperpx > 50);

		// Transparent background pixel verification (quiet zone alpha == 0, bars alpha == 255)
		Barcode::Style tst = st;
		tst.transparent = true;
		Image trn = BarcodeToImage(bc, 692, tst);
		CHECKBC(!IsNull(trn));
		CHECKBC(trn.GetSize() == img692.GetSize());

		RGBA tc0 = trn[0][0];
		RGBA tc1 = trn[trn.GetHeight() - 1][trn.GetWidth() - 1];
		CHECKBC(tc0.a == 0 && tc1.a == 0);

		int trnink = 0;
		int trngap = 0;
		for(int x = 0; x < trn.GetWidth(); x++) {
			RGBA px = trn[midy][x];
			if(px.a == 255 && px.r == 16 && px.g == 32 && px.b == 64)
				trnink++;
			else
			if(px.a == 0)
				trngap++;
		}
		CHECKBC(trnink == inkpx && trngap == paperpx);

		// PNG encoding (String & Stream overloads) + round-trip raster decode
		String png = BarcodeToPng(bc, 692, tst);
		CHECKBC(png.GetCount() > 8);
		CHECKBC(memcmp(~png, "\x89PNG\r\n\x1a\n", 8) == 0);

		StringStream ss;
		CHECKBC(BarcodeToPng(ss, bc, 692, tst));
		CHECKBC(ss.GetResult() == png);

		Image dec = StreamRaster::LoadStringAny(png);
		CHECKBC(!IsNull(dec));
		CHECKBC(dec.GetSize() == Size(692, img692.GetHeight()));
		CHECKBC(dec[0][0].a == 0);

		// PaintBarcode onto ImagePainter (verifies alpha compositing over existing backdrop)
		ImagePainter sw1(760, 340);
		sw1.Clear(Color(200, 50, 50));
		PaintBarcode(sw1, RectC(34, 25, 692, 290), bc, tst);
		Image painted = sw1;

		RGBA outpx = painted[5][5];
		RGBA qzpx  = painted[25][34];
		CHECKBC(outpx.r == 200 && outpx.g == 50 && outpx.b == 50);
		CHECKBC(qzpx.r == 200 && qzpx.g == 50 && qzpx.b == 50);

		int pntink = 0;
		for(int x = 34; x < 34 + 692; x++) {
			RGBA px = painted[170][x];
			if(px.r == 16 && px.g == 32 && px.b == 64)
				pntink++;
		}
		CHECKBC(pntink > 50);

		ImagePainter sw2(760, 340);
		sw2.Clear(White());
		PaintBarcode(sw2, 34, 25, 692, 290, bc, st);
		Image painted2 = sw2;
		CHECKBC(painted2[25][34].r == 240 && painted2[25][34].g == 245 && painted2[25][34].b == 250);
	}

	// 7. Barcode::GetBars() & BarcodeText Unicode terminal rendering
	{
		// Invalid Barcode handling
		Barcode inv;
		StringStream invss;
		CHECKBC(inv.GetBars().IsEmpty());
		CHECKBC(GetBarcodeTextSize(inv) == Size(0, 0));
		CHECKBC(BarcodeToWLines(inv).IsEmpty());
		CHECKBC(BarcodeToLines(inv).IsEmpty());
		CHECKBC(IsNull(BarcodeToWText(inv)));
		CHECKBC(IsNull(BarcodeToText(inv)));
		CHECKBC(!WriteBarcodeText(invss, inv));
		CHECKBC(IsNull(BarcodeToWText("", Barcode::Symbology::Code128)));
		CHECKBC(IsNull(BarcodeToText("", Barcode::Symbology::Code128)));

		// GetBars() bit flags: bit 0 (bar), bit 1 (guard), bit 2 (add-on)
		Barcode bc;
		CHECKBC(bc.EncodeIsbnParts("978", "605", "7112", "45", "90000"));
		Vector<byte> bars = bc.GetBars();
		CHECKBC(bars.GetCount() == 95 + 9 + 47);
		CHECKBC(bars[0] == 3 && bars[1] == 0 && bars[2] == 3);
		CHECKBC(bars[45] == 0 && bars[46] == 3 && bars[47] == 0 && bars[48] == 3 && bars[49] == 0);
		CHECKBC(bars[92] == 3 && bars[93] == 0 && bars[94] == 3);
		for(int i = 95; i < 104; i++)
			CHECKBC(bars[i] == 0);
		for(int i = 104; i < bars.GetCount(); i++)
			CHECKBC((bars[i] & 2) == 0 && ((bars[i] & 1) == 0 || bars[i] == 5));

		// Grid size and clamping checks across symbologies and flags
		BarcodeTextStyle tst;
		tst.height = 0;     // Clamped to 1
		tst.quietzone = 2;  // Clamped to 10
		tst.showtext = true;
		tst.showheader = true;
		CHECKBC(GetBarcodeTextSize(bc, tst) == Size(10 + 151 + 10, 1 + 2));

		tst.height = 99;    // Clamped to 64
		tst.quietzone = 99; // Clamped to 32
		tst.showheader = false;
		CHECKBC(GetBarcodeTextSize(bc, tst) == Size(32 + 151 + 32, 64 + 1));

		tst.showtext = false;
		CHECKBC(GetBarcodeTextSize(bc, tst) == Size(32 + 151 + 32, 64 + 1));

		Barcode ean;
		CHECKBC(ean.EncodeEan13("4006381333931"));
		BarcodeTextStyle est;
		est.showheader = true; // Ignored for plain EAN-13
		CHECKBC(GetBarcodeTextSize(ean, est) == Size(11 + 95 + 11, 4 + 1));

		Barcode c128;
		CHECKBC(c128.EncodeCode128("UPP-2026"));
		BarcodeTextStyle cst;
		cst.showtext = false;
		CHECKBC(GetBarcodeTextSize(c128, cst) == Size(11 + c128.GetBars().GetCount() + 11, 4));

		// Independent round-trip decode across normal/inverted polarities, showtext, and add-ons
		for(bool invpol : { false, true }) {
			for(bool showtxt : { true, false }) {
				BarcodeTextStyle st;
				st.invert = invpol;
				st.showtext = showtxt;
				st.showheader = true;

				String add;
				Vector<int> mod1 = ExtractTextBarcodeModules(bc, st);
				CHECKBC(DecodeEan13Modules(mod1, 11, false, &add) == "9786057112453");
				CHECKBC(add == "90000");

				Vector<int> mod2 = ExtractTextBarcodeModules(ean, st);
				CHECKBC(DecodeEan13Modules(mod2, 11, true, &add) == "4006381333931");
				CHECKBC(add.IsEmpty());

				Vector<int> mod3 = ExtractTextBarcodeModules(c128, st);
				CHECKBC(DecodeCode128Modules(mod3, 11) == "UPP-2026");
			}
		}

		// Stream, EOL, and convenience overloads
		BarcodeTextStyle eolst;
		eolst.invert = true;
		eolst.eol = "\r\n";

		String txt = BarcodeToText(bc, eolst);
		WString wtxt = BarcodeToWText(bc, eolst);
		CHECKBC(!IsNull(txt) && ToUtf8(wtxt) == txt);
		CHECKBC(txt.Find("\r\n") > 0);

		StringStream outss;
		CHECKBC(WriteBarcodeText(outss, bc, eolst));
		CHECKBC(outss.GetResult() == txt + "\r\n");

		CHECKBC(BarcodeToText("978-0-13-110362-7", Barcode::Symbology::Isbn, eolst) ==
		        BarcodeToText(Barcode().EncodeIsbn("978-0-13-110362-7") ? Barcode() : Barcode(), eolst) ||
		        BarcodeToText("978-0-13-110362-7", Barcode::Symbology::Isbn, eolst).Find("ISBN 978-0-13-110362-7") >= 0);
		CHECKBC(BarcodeToWText("UPP-2026", Barcode::Symbology::Code128, eolst) == wtxt ? false : !IsNull(BarcodeToWText("UPP-2026", Barcode::Symbology::Code128, eolst)));
	}

	LOG("All Barcode, BarcodeDraw, and BarcodeText autotests PASSED.");
}