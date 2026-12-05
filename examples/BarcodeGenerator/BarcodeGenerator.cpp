#include "BarcodeGenerator.h"

using namespace Upp;

BarcodeGenWindow::BarcodeGenWindow()
{
	CtrlLayout(*this, t_("Barcode Generator"));
	CenterScreen();

	symdrop.Add((int)Barcode::Symbology::Isbn, t_("ISBN-10 / ISBN-13"));
	symdrop.Add((int)Barcode::Symbology::Ean13, t_("EAN-13"));
	symdrop.Add((int)Barcode::Symbology::Code128, t_("Code 128"));
	symdrop.SetIndex(0);

	prefixdrop.Add("978");
	prefixdrop.Add("979");
	prefixdrop.SetIndex(0);

	groupedit.SetFilter(CharFilterDigit).MaxChars(5);
	pubedit.SetFilter(CharFilterDigit).MaxChars(7);
	titleedit.SetFilter(CharFilterDigit).MaxChars(6);
	addonedit.SetFilter(CharFilterDigit).MaxChars(5);

	groupedit <<= "605";
	pubedit   <<= "7112";
	titleedit <<= "45";
	addonedit <<= "90000";

	lastisbn  = "979-887-2219-66-8";
	lastean   = "4006381333931";
	lastc128  = "INV-2026-004812";
	lastaddon = "90000";

	addonhintlbl.SetInk(SColorDisabled());

	statuslbl.SetFrame(NullFrame());
	statuslbl.Background(Null);
	statuslbl.NoSb();
	statuslbl.NoWantFocus();
	statuslbl.HMargins(0);
	statuslbl.VMargins(Zy(2));
	statuslbl.WhenLink = [](const String& url) { LaunchWebBrowser(url); };

	themedrop.Add(0, t_("Classic (Black / White)"));
	themedrop.Add(1, t_("Transparent (Black)"));
	themedrop.Add(2, t_("Transparent (White)"));
	themedrop.Add(3, t_("Dark Theme (Light / Dark)"));
	themedrop.Add(4, t_("Navy / White"));
	themedrop.SetIndex(0);

	headeropt <<= true;
	textopt   <<= true;

	resedit.MinMax(256, 8192);
	resedit.SetInc(200) <<= 1200;
	for(int sz : { 600, 1200, 2400, 4800 })
		resedit.AddList(sz);

	symdrop.WhenAction    = [=] { OnSymbologyChanged(); };
	dataedit.WhenAction   = [=] { OnDataChanged(); };
	addonedit.WhenAction  = [=] { OnDataChanged(); };
	prefixdrop.WhenAction = [=] { OnPartsChanged(); };
	groupedit.WhenAction  = [=] { OnPartsChanged(); };
	pubedit.WhenAction    = [=] { OnPartsChanged(); };
	titleedit.WhenAction  = [=] { OnPartsChanged(); };
	nextbtn.WhenAction    = [=] { IncrementTitle(); };

	themedrop.WhenAction  = [=] { SyncStyle(); };
	headeropt.WhenAction  = [=] { SyncStyle(); };
	textopt.WhenAction    = [=] { SyncStyle(); };
	resedit.WhenAction    = [=] { UpdateStatus(); };

	helpbtn.WhenAction    = [=] { ShowAbout(); };
	copypngbtn.WhenAction = [=] { CopyPng(); };
	copysvgbtn.WhenAction = [=] { CopySvg(); };
	savepngbtn.WhenAction = [=] { SavePng(); };
	savesvgbtn.WhenAction = [=] { SaveSvg(); };

	dataedit <<= lastisbn;
	dataedit.WhenAction();
	
	UpdateControls();
	SyncStyle();
	OnPartsChanged();
}

Size BarcodeGenWindow::GetMinSize() const
{
	return Size(Zx(680), Zy(520));
}

void BarcodeGenWindow::Layout()
{
	WithBarcodeGenLayout<TopWindow>::Layout();
	UpdatePreview();
}

Barcode::Symbology BarcodeGenWindow::GetSymbology() const
{
	return (Barcode::Symbology)(int)~symdrop;
}

void BarcodeGenWindow::UpdateControls()
{
	Barcode::Symbology sym = GetSymbology();
	bool isisbn  = sym == Barcode::Symbology::Isbn;
	bool isean   = sym == Barcode::Symbology::Ean13;
	bool hasrow2 = isisbn || isean;

	if(isisbn) {
		datalbl.SetLabel(t_("ISBN:"));
		dataedit.MaxChars(32);
	}
	else
	if(isean) {
		datalbl.SetLabel(t_("EAN-13:"));
		dataedit.MaxChars(24);
	}
	else {
		datalbl.SetLabel(t_("Text:"));
		dataedit.MaxChars(128);
	}

	partslbl.Show(isisbn);
	prefixdrop.Show(isisbn);
	dash1.Show(isisbn);
	groupedit.Show(isisbn);
	dash2.Show(isisbn);
	pubedit.Show(isisbn);
	dash3.Show(isisbn);
	titleedit.Show(isisbn);
	nextbtn.Show(isisbn);
	isbn10lbl.Show(isisbn);

	addonlbl.Show(hasrow2);
	addonedit.Show(hasrow2);
	addonhintlbl.Show(isean);

	if(isisbn) {
		addonlbl.LeftPosZ(400, 48);
		addonedit.LeftPosZ(450, 64);
	}
	else
	if(isean) {
		addonlbl.LeftPosZ(8, 64);
		addonedit.LeftPosZ(76, 64);
	}

	headeropt.Show(isisbn);
	headeropt.Enable(isisbn);
	if(isisbn) {
		textopt.SetLabel(t_("Digits"));
		textopt.LeftPosZ(360, 128);
	}
	else {
		textopt.SetLabel(isean ? t_("Digits") : t_("Human-readable text"));
		textopt.LeftPosZ(258, 160);
	}

	int ytheme  = hasrow2 ? 60 : 34;
	int ystatus = hasrow2 ? 86 : 60;
	int yprev   = hasrow2 ? 110 : 84;

	themelbl.TopPosZ(ytheme, 20);
	themedrop.TopPosZ(ytheme, 20);
	headeropt.TopPosZ(ytheme, 20);
	textopt.TopPosZ(ytheme, 20);
	reslbl.TopPosZ(ytheme, 20);
	resedit.TopPosZ(ytheme, 20);

	statuslbl.TopPosZ(ystatus, 20);
	dimlbl.TopPosZ(ystatus, 20);
	preview.VSizePosZ(yprev, 40);
}

void BarcodeGenWindow::SetStatus(const String& text, Color ink)
{
	String qtf;
	qtf << Format("[A2@(%d.%d.%d) ", ink.GetR(), ink.GetG(), ink.GetB())
	    << DeQtf(text) << "]";
	statuslbl.SetQTF(qtf);
}

void BarcodeGenWindow::SetIsbnStatus(const char *fmt, const String& add)
{
	Color ink = SColorDisabled();
	String sty = Format("A2@(%d.%d.%d)", ink.GetR(), ink.GetG(), ink.GetB());
	String url = "https://isbnsearch.org/isbn/" + bc.GetIsbn13(false);
	String lnk = "[^" + DeQtf(url) + "^A2 " + DeQtf(bc.GetIsbn13(true)) + "]";

	String s = fmt;
	int p = s.Find("%s");
	String qtf = "[" + sty + " ";
	if(p >= 0) {
		qtf << DeQtf(s.Left(p)) << "]" << lnk;
		String tail = s.Mid(p + 2);
		if(!tail.IsEmpty())
			qtf << "[" + sty + " " << DeQtf(tail) << "]";
	}
	else
		qtf << DeQtf(s) << "]";

	if(!add.IsEmpty())
		qtf << "[" + sty + " " << DeQtf("  •  " + Format(t_("Add-on: %s"), add)) << "]";

	statuslbl.SetQTF(qtf);
}

void BarcodeGenWindow::SyncPartsFromIsbn()
{
	Vector<String> pts = Split(bc.GetIsbn13(true), '-');
	if(pts.GetCount() != 5)
		return;
	int idx = prefixdrop.Find(pts[0]);
	if(idx >= 0)
		prefixdrop.SetIndex(idx);
	groupedit <<= pts[1];
	pubedit   <<= pts[2];
	titleedit <<= pts[3];
}

void BarcodeGenWindow::SyncStyle()
{
	style.showheader  = ~headeropt;
	style.showtext    = ~textopt;
	style.transparent = false;

	switch((int)~themedrop) {
	case 0:
		style.ink   = Color(18, 20, 24);
		style.paper = White();
		break;
	case 1:
		style.ink         = Color(18, 20, 24);
		style.paper       = White();
		style.transparent = true;
		break;
	case 2:
		style.ink         = Color(245, 246, 248);
		style.paper       = Color(24, 25, 28);
		style.transparent = true;
		break;
	case 3:
		style.ink   = Color(242, 244, 248);
		style.paper = Color(24, 25, 28);
		break;
	case 4:
		style.ink   = Color(22, 56, 118);
		style.paper = White();
		break;
	}

	UpdateStatus();
	UpdatePreview();
}

void BarcodeGenWindow::UpdatePreview()
{
	Size sz = preview.GetSize();
	if(!valid || sz.cx <= Zx(16) || sz.cy <= Zy(16)) {
		preview.SetImage(Null);
		return;
	}
	preview.SetImage(BarcodeToImage(bc, Size(sz.cx - Zx(16), sz.cy - Zy(16)), style));
}

void BarcodeGenWindow::UpdateStatus()
{
	copypngbtn.Enable(valid);
	copysvgbtn.Enable(valid);
	savepngbtn.Enable(valid);
	savesvgbtn.Enable(valid);

	if(!valid) {
		isbn10lbl.SetLabel("");
		dimlbl.SetLabel("");
		return;
	}

	if(GetSymbology() == Barcode::Symbology::Isbn) {
		String s10 = bc.GetIsbn10(true);
		isbn10lbl.SetLabel(IsNull(s10) ? (String) t_("ISBN-10: N/A")
		                               : Format(t_("ISBN-10: %s"), s10));
	}
	else
		isbn10lbl.SetLabel("");

	Sizef msz = bc.GetModuleSize(style);
	int w = GetExportPx();
	int h = max(1, (int)round(w * msz.cy / msz.cx));
	dimlbl.SetLabel(Format(t_("Export: %d × %d px"), w, h));
}

void BarcodeGenWindow::OnSymbologyChanged()
{
	Barcode::Symbology sym = GetSymbology();
	UpdateControls();

	syncing = true;
	if(sym == Barcode::Symbology::Isbn) {
		dataedit <<= lastisbn;
		addonedit <<= lastaddon;
	}
	else if(sym == Barcode::Symbology::Ean13) {
		dataedit <<= lastean;
		addonedit <<= lastaddon;
	}
	else
		dataedit <<= lastc128;
	syncing = false;

	OnDataChanged();
}

void BarcodeGenWindow::OnDataChanged()
{
	if(syncing)
		return;
	syncing = true;

	Barcode::Symbology sym = GetSymbology();
	String txt = ~dataedit;
	String add = sym == Barcode::Symbology::Code128 ? String() : String(~addonedit);

	if(sym == Barcode::Symbology::Isbn) {
		lastisbn = txt;
		lastaddon = add;
	}
	else
	if(sym == Barcode::Symbology::Ean13) {
		lastean = txt;
		lastaddon = add;
	}
	else
		lastc128 = txt;

	if(sym == Barcode::Symbology::Code128) {
		if(txt.IsEmpty()) {
			bc.Clear();
			valid = false;
			SetStatus(t_("Enter ASCII text to generate a Code 128 barcode"));
		}
		else
		if(!bc.EncodeCode128(txt)) {
			valid = false;
			SetStatus(t_("Code 128 supports up to 128 ASCII characters (0–127)"), SRed());
		}
		else {
			valid = true;
			SetStatus(Format(t_("Code 128  •  %d characters"), txt.GetCount()));
		}
	}
	else
	if(sym == Barcode::Symbology::Ean13) {
		if(TrimBoth(txt).IsEmpty()) {
			bc.Clear();
			valid = false;
			SetStatus(t_("Enter 12 digits (auto check digit) or 13 digits"));
		}
		else
		if(!add.IsEmpty() && add.GetCount() != 2 && add.GetCount() != 5) {
			bc.Clear();
			valid = false;
			SetStatus(t_("Add-on code must be empty, 2 digits, or 5 digits"), SRed());
		}
		else
		if(!bc.EncodeEan13(txt, add)) {
			valid = false;
			SetStatus(t_("Invalid EAN-13 (requires 12 digits or 13 digits with valid check digit)"), SRed());
		}
		else {
			valid = true;
			String msg = Format(t_("Valid EAN-13: %s"), bc.GetCode());
			if(!add.IsEmpty())
				msg << "  •  " << Format(t_("Add-on: %s"), add);
			SetStatus(msg);
		}
	}
	else {
		if(TrimBoth(txt).IsEmpty()) {
			bc.Clear();
			valid = false;
			SetStatus(t_("Enter an ISBN-10/13 or fill the prefix, group, publisher, and title fields"));
		}
		else
		if(!add.IsEmpty() && add.GetCount() != 2 && add.GetCount() != 5) {
			bc.Clear();
			valid = false;
			SetStatus(t_("Add-on code must be empty, 2 digits, or 5 digits"), SRed());
		}
		else
		if(!bc.EncodeIsbn(txt, add)) {
			valid = false;
			SetStatus(t_("Invalid ISBN-10 or ISBN-13 (check length or check digit)"), SRed());
		}
		else {
			valid = true;
			SyncPartsFromIsbn();
			SetIsbnStatus(t_("Valid ISBN-13: %s"), add);
		}
	}

	UpdateStatus();
	UpdatePreview();
	syncing = false;
}

void BarcodeGenWindow::OnPartsChanged()
{
	if(syncing || GetSymbology() != Barcode::Symbology::Isbn)
		return;
	syncing = true;

	String pfx = ~prefixdrop;
	String grp = ~groupedit;
	String pub = ~pubedit;
	String tit = ~titleedit;
	String add = ~addonedit;
	lastaddon = add;

	int len = pfx.GetCount() + grp.GetCount() + pub.GetCount() + tit.GetCount();

	if(!add.IsEmpty() && add.GetCount() != 2 && add.GetCount() != 5) {
		bc.Clear();
		valid = false;
		SetStatus(t_("Add-on code must be empty, 2 digits, or 5 digits"), SRed());
	}
	else
	if(grp.IsEmpty() || pub.IsEmpty() || tit.IsEmpty() || len != 12) {
		bc.Clear();
		valid = false;
		SetStatus(Format(t_("Parts require 12 digits before check digit (%d/12)"), len));
	}
	else
	if(bc.EncodeIsbnParts(pfx, grp, pub, tit, add)) {
		valid = true;
		lastisbn = bc.GetIsbn13(true);
		dataedit <<= lastisbn;
		SetIsbnStatus(t_("Generated ISBN-13: %s"), add);
	}

	UpdateStatus();
	UpdatePreview();
	syncing = false;
}

void BarcodeGenWindow::IncrementTitle()
{
	String tit = ~titleedit;
	if(tit.IsEmpty())
		return;
	int w = tit.GetCount();
	int val = StrInt(tit) + 1;
	String next = FormatIntDec(val, w, '0');
	if(next.GetCount() > w)
		next = next.Right(w);
	titleedit <<= next;
	OnPartsChanged();
}

int BarcodeGenWindow::GetExportPx() const
{
	return clamp(Nvl((int)~resedit, 1200), 256, 8192);
}

Barcode::Style BarcodeGenWindow::GetSvgStyle() const
{
	Barcode::Style s = style;
	s.pixelsize = GetExportPx();
	return s;
}

String BarcodeGenWindow::GetBaseFileName() const
{
	Barcode::Symbology sym = bc.GetSymbology();
	if(sym == Barcode::Symbology::Isbn)
		return "isbn-" + bc.GetIsbn13(true);
	if(sym == Barcode::Symbology::Ean13)
		return "ean13-" + bc.GetCode();

	String raw = bc.GetCode();
	String clean;
	for(int i = 0; i < min(raw.GetCount(), 48); i++) {
		int c = (byte)raw[i];
		clean.Cat(IsAlNum(c) || c == '-' || c == '_' || c == '.' ? c : '_');
	}
	return "code128-" + (clean.IsEmpty() ? String("barcode") : clean);
}

void BarcodeGenWindow::FlashButton(Button& btn, const char *done, const char *orig, int id)
{
	btn.SetLabel(done);
	KillTimeCallback(id);
	SetTimeCallback(1200, [&btn, orig] { btn.SetLabel(orig); }, id);
}

void BarcodeGenWindow::CopyPng()
{
	if(!valid)
		return;
	if(Image img = BarcodeToImage(bc, GetExportPx(), style); !IsNull(img)) {
		WriteClipboardImage(img);
		FlashButton(copypngbtn, t_("Copied"), t_("Copy PNG"), 1);
	}
}

void BarcodeGenWindow::CopySvg()
{
	if(!valid)
		return;
	if(String svg = bc.ToSvg(GetSvgStyle()); !IsNull(svg)) {
		WriteClipboardText(svg);
		FlashButton(copysvgbtn, t_("Copied"), t_("Copy SVG"), 2);
	}
}

void BarcodeGenWindow::SavePng()
{
	if(!valid)
		return;
	fs.ClearTypes();
	fs.Type(t_("PNG Image (*.png)"), "*.png");
	fs.DefaultExt("png");
	fs <<= GetBaseFileName() + ".png";
	if(!fs.ExecuteSaveAs(t_("Save PNG")))
		return;
	if(String png = BarcodeToPng(bc, GetExportPx(), style); !IsNull(png) && SaveFile(~fs, png))
		FlashButton(savepngbtn, t_("Saved"), t_("Save PNG"), 3);
}

void BarcodeGenWindow::SaveSvg()
{
	if(!valid)
		return;
	fs.ClearTypes();
	fs.Type(t_("SVG Vector (*.svg)"), "*.svg");
	fs.DefaultExt("svg");
	fs <<= GetBaseFileName() + ".svg";
	if(!fs.ExecuteSaveAs(t_("Save SVG")))
		return;
	if(String svg = bc.ToSvg(GetSvgStyle()); !IsNull(svg) && SaveFile(~fs, svg))
		FlashButton(savesvgbtn, t_("Saved"), t_("Save SVG"), 4);
}

void BarcodeGenWindow::ShowAbout()
{
	String qtf;
	qtf << "[= [* " << DeQtf(t_("Barcode Generator")) << "]&]"
	    << "[=* &]"
	    << "[= " << DeQtf(t_("ISO 2108 ISBN-10/13, ISO/IEC 15420 EAN-13, and ISO/IEC 15417 Code 128 PNG/SVG generator.")) << "&]"
	    << "[0 &]"
	    << "[= [2 © 2021-2026, ][^https`:`/`/www`.github`.com`/ismail`-yilmaz^2 İsmail Yılmaz]&]"
	    << "[= [2 " << DeQtf(t_("All rights reserved.")) << "]&]"
	    << "[0 &]"
	    << "[= [1 " << DeQtf(t_("Built with ")) << "][^https`:`/`/www`.ultimatepp`.org^1 U`+`+][1 .]&]"
	    << "[ ]";
	PromptOK(~qtf);
}

GUI_APP_MAIN
{
	BarcodeGenWindow().Run();
}