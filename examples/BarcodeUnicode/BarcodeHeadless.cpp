#include <BarcodeText/BarcodeText.h>

using namespace Upp;

CONSOLE_APP_MAIN
{
	if(Barcode bc; bc.EncodeIsbn("978-0-13-110362-7")) {
		BarcodeTextStyle st;
		st.invert = true; // light bars on dark terminal background
		WriteBarcodeText(Cout(), bc, st);
	}
}