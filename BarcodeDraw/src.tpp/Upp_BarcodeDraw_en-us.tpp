topic "BarcodeDraw";
[i448;a25;kKO9;2 $$1,0#37138531426314131252341829483380:class]
[l288;2 $$2,2#27521748481378242620020725143825:desc]
[0 $$3,0#96390100711032703541132217272105:end]
[H6;0 $$4,0#05600065144404261032431302351956:begin]
[i448;a25;kKO9;2 $$5,0#37138531426314131252341829483370:item]
[l288;a4;*@5;1 $$6,6#70004532496200323422659154056402:requirement]
[l288;i1121;b17;O9;~~~.1408;2 $$7,0#10431211400427159095818037425705:param]
[i448;b42;O9;2 $$8,8#61672508125594000341940100500538:tparam]
[b42;2 $$9,9#13035079074754324216151401829390:normal]
[2 $$0,0#00000000000000000000000000000000:Default]
[{_} 
[ {{10000@(113.42.0) [s0;%% [*@7;4 BarcodeDraw]]}}&]
[s0; &]
[s2; This package extends [^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode^ B
arcode] with anti`-aliased raster rendering via Painter, direct 
painting onto any U`+`+ Draw surface, Image generation with optional 
alpha transparency, U`+`+ Font face selection, and PNG encoding.&]
[s0; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Function List]]}}&]
[s3; &]
[s5;:Upp`:`:PaintBarcode`(Draw`&`,const Rect`&`,const Barcode`&`,const Barcode`:`:Style`&`,Font`): [@(0.0.255) v
oid] [* PaintBarcode](Draw[@(0.0.255) `&] [*@3 w], [@(0.0.255) const] 
Rect[@(0.0.255) `&] [*@3 r], [@(0.0.255) const] Barcode[@(0.0.255) `&] 
[*@3 bc], [@(0.0.255) const] Barcode`::Style[@(0.0.255) `&] [*@3 style] 
[@(0.0.255) `=] Barcode`::Style(), Font [*@3 font] [@(0.0.255) `=] Null)&]
[s5;:Upp`:`:PaintBarcode`(Draw`&`,int`,int`,int`,int`,const Barcode`&`,const Barcode`:`:Style`&`,Font`): [@(0.0.255) v
oid] [* PaintBarcode](Draw[@(0.0.255) `&] [*@3 w], [@(0.0.255) int] [*@3 x], 
[@(0.0.255) int] [*@3 y], [@(0.0.255) int] [*@3 cx], [@(0.0.255) int] [*@3 cy], 
[@(0.0.255) const] Barcode[@(0.0.255) `&] [*@3 bc], [@(0.0.255) const] 
Barcode`::Style[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] Barcode`::Style(), 
Font [*@3 font] [@(0.0.255) `=] Null)&]
[s2;%% Renders [%-*@3 bc] centered inside rectangle [%-*@3 r] (or [%-*@3 x], 
[%-*@3 y], [%-*@3 cx], [%-*@3 cy]) on target Draw context [%-*@3 w] using 
[%-*@3 style]. The barcode scales uniformly to fit within the rectangular 
area while preserving aspect ratio. When [%-*@3 font] is non`-Null 
and specifies a face name, it overrides [C@5 style.fontface]. Does 
nothing if [%-*@3 bc] is invalid or [%-*@3 r] (or [%-*@3 x], [%-*@3 y], 
[%-*@3 cx], [%-*@3 cy]) is empty.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:BarcodeToImage`(const Barcode`&`,Size`,const Barcode`:`:Style`&`,Font`): I
mage [* BarcodeToImage]([@(0.0.255) const] Barcode[@(0.0.255) `&] [*@3 bc], 
Size [*@3 sz], [@(0.0.255) const] Barcode`::Style[@(0.0.255) `&] [*@3 style] 
[@(0.0.255) `=] Barcode`::Style(), Font [*@3 font] [@(0.0.255) `=] Null)&]
[s5;:Upp`:`:BarcodeToImage`(const Barcode`&`,int`,const Barcode`:`:Style`&`,Font`): I
mage [* BarcodeToImage]([@(0.0.255) const] Barcode[@(0.0.255) `&] [*@3 bc], 
[@(0.0.255) int] [*@3 pxwidth] [@(0.0.255) `=] [@3 600], [@(0.0.255) const] 
Barcode`::Style[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] Barcode`::Style(), 
Font [*@3 font] [@(0.0.255) `=] Null)&]
[s2;%% Renders [%-*@3 bc] into an anti`-aliased [^topic`:`/`/Draw`/src`/Image`_en`-us^ Im
age] of dimensions [%-*@3 sz] (clamped to [C@5 1..16384]) or width 
[%-*@3 pxwidth] (clamped to [C@5 1..16384], with height scaled proportionally). 
When [%-*@3 font] is non`-Null and specifies a face name, it overrides 
[C@5 style.fontface]. When [C^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode`:`:Style`:`:transparent^@5 s
tyle.transparent] is true or [C^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode`:`:Style`:`:paper^@5 s
tyle.paper] is [C@5 Null], the returned [^topic`:`/`/Draw`/src`/Image`_en`-us^ Image] 
preserves a transparent alpha channel. Returns [C@5 Null] if [%-*@3 bc] 
is invalid, encoding fails, or the requested dimensions are non`-positive.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:BarcodeToPng`(Stream`&`,const Barcode`&`,int`,const Barcode`:`:Style`&`,Font`): [@(0.0.255) b
ool] [* BarcodeToPng](Stream[@(0.0.255) `&] [*@3 out], [@(0.0.255) const] 
Barcode[@(0.0.255) `&] [*@3 bc], [@(0.0.255) int] [*@3 pxwidth] [@(0.0.255) `=] 
[@3 600], [@(0.0.255) const] Barcode`::Style[@(0.0.255) `&] [*@3 style] 
[@(0.0.255) `=] Barcode`::Style(), Font [*@3 font] [@(0.0.255) `=] Null)&]
[s5;:Upp`:`:BarcodeToPng`(const Barcode`&`,int`,const Barcode`:`:Style`&`,Font`): Str
ing [* BarcodeToPng]([@(0.0.255) const] Barcode[@(0.0.255) `&] [*@3 bc], 
[@(0.0.255) int] [*@3 pxwidth] [@(0.0.255) `=] [@3 600], [@(0.0.255) const] 
Barcode`::Style[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] Barcode`::Style(), 
Font [*@3 font] [@(0.0.255) `=] Null)&]
[s2;%% Encodes [%-*@3 bc] as a PNG image of width [%-*@3 pxwidth] (clamped 
to [C@5 32..16384], with height scaled proportionally), either 
writing directly to output stream [%-*@3 out] (returning true on 
success, or false on invalid input, non`-positive width, or stream 
error) or returning the encoded PNG bytes as a String (or a void 
String on failure).&]
[s0;%% ]]