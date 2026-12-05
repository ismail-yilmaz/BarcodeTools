#include <BarcodeDraw/BarcodeDraw.h>

using namespace Upp;

CONSOLE_APP_MAIN
{
	if(Barcode bc; bc.EncodeIsbn("979-887-2219-66-8")) {
		String path = GetTempFileName() + ".png";
		if(String png = BarcodeToPng(bc, 600); !IsNull(png) && SaveFile(path, png))
			LaunchWebBrowser(path);
	}
}