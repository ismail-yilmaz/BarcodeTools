#ifndef _Upp_Barcode_h_
#define _Upp_Barcode_h_

#include <Core/Core.h>

namespace Upp {

class Barcode {
public:
	enum class Symbology {
		Ean13,
		Isbn,
		Code128
	};

	struct Style {
		Color  ink;
		Color  paper;
		String fontface;
		bool   transparent;
		bool   showtext;
		bool   showheader;
		int    quietzone;
		int    modulesize;
		int    pixelsize;

		Style();
	};

	Barcode() {}

	void           Clear();
	bool           EncodeEan13(const String& digits, const String& addon = Null);
	bool           EncodeIsbn(const String& isbn, const String& addon = Null);
	bool           EncodeIsbnParts(const String& prefix, const String& group, const String& publisher, const String& title, const String& addon = Null);
	bool           EncodeCode128(const String& text);
	bool           Encode(const String& data, Symbology sym = Symbology::Code128, const String& addon = Null);

	bool           IsValid() const                  { return !code.IsEmpty(); }
	operator       bool() const                     { return IsValid();}
	
	Symbology      GetSymbology() const             { return symbology; }
	String         GetCode() const                  { return code; }
	String         GetFormatted() const             { return formatted; }
	String         GetAddon() const                 { return addon; }
	String         GetIsbn13(bool hyphenated = false) const;
	String         GetIsbn10(bool hyphenated = false) const;
	Sizef          GetModuleSize(const Style& style = Style()) const;

	bool           WriteSvg(Stream& out, const Style& style = Style()) const;
	String         ToSvg(const Style& style = Style()) const;

	static String  NormalizeIsbn(const String& s);
	static int     CalcCheckDigit10(const String& d9);
	static int     CalcCheckDigit13(const String& d12);
	static bool    IsValidEan13(const String& s);
	static bool    IsValidIsbn10(const String& s);
	static bool    IsValidIsbn13(const String& s);
	static bool    IsValidIsbn(const String& s);
	
	Vector<byte>   GetBars() const;

private:
	Symbology      symbology = Symbology::Code128;
	String         code;
	String         formatted;
	String         addon;
};

}

#endif