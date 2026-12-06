topic "BarcodeText";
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
[ {{10000@(113.42.0) [s0;%% [*@7;4 BarcodeText]]}}&]
[s0; &]
[s2; This package extends [^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode^ B
arcode] with Unicode block`-element text rendering for terminal 
emulators and text user interfaces (TUIs), mapping each barcode 
module [C@5 1:1] to a terminal character column ([C@5 U`+2588] / space) 
to preserve exact bar`-to`-space width ratios across UTF`-8 ([C@5 String]), 
UTF`-32 ([C@5 WString]), line vector, and [C@5 Stream] outputs.&]
[s0; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Structures]]}}&]
[s3; &]
[s1;:Upp`:`:BarcodeTextStyle: [@(0.0.255)3 struct][3  ][*3 BarcodeTextStyle]&]
[s2;%% Text rendering parameters passed to [^topic`:`/`/BarcodeText`/src`/Upp`_BarcodeText`_en`-us^ B
arcodeText] formatting and measurement functions:&]
[s3; &]
[s4; &]
[s5;:Upp`:`:BarcodeTextStyle`:`:height: [@(0.0.255) int] [* height]&]
[s2;%% Number of character rows used to render the barcode bars, 
clamped to [C@5 1..64]. Defaults to [C@5 4].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:BarcodeTextStyle`:`:quietzone: [@(0.0.255) int] [* quietzone]&]
[s2;%% Left and right quiet`-zone margin width in columns, clamped 
to [C@5 10..32]. Defaults to [C@5 11].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:BarcodeTextStyle`:`:invert: [@(0.0.255) bool] [* invert]&]
[s2;%% When true, inverts bar/space polarity so light spaces and 
quiet zones render as filled [C@5 U`+2588] blocks and dark bars 
render as spaces (recommended for dark terminal backgrounds). 
Defaults to [C@5 false].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:BarcodeTextStyle`:`:showtext: [@(0.0.255) bool] [* showtext]&]
[s2;%% When true, renders human`-readable digits or payload text 
aligned beneath the bars. When false on EAN`-13 or ISBN barcodes, 
appends a half`-block guard`-bar extension row ([C@5 U`+2580] or 
[C@5 U`+2584]). Defaults to [C@5 true].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:BarcodeTextStyle`:`:showheader: [@(0.0.255) bool] [* showheader]&]
[s2;%% When true (along with [C showtext]) and symbology is [^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode`:`:Symbology`:`:Isbn^ B
arcode`::Symbology`::Isbn], renders the centered [C@5 ISBN] header 
row above the bars. Defaults to [C@5 true].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:BarcodeTextStyle`:`:eol: String [* eol]&]
[s2;%% Line separator appended between or after rendered rows. Defaults 
to [C@5 `"`\n`"].&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Function List]]}}&]
[s3; &]
[s5;:Upp`:`:GetBarcodeTextSize`(const Barcode`&`,const BarcodeTextStyle`&`): Size 
[* GetBarcodeTextSize]([@(0.0.255) const] Barcode[@(0.0.255) `&] [*@3 bc], 
[@(0.0.255) const] BarcodeTextStyle[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] 
BarcodeTextStyle())&]
[s2;%% Returns the character grid dimensions (columns in [C@5 cx], 
rows in [C@5 cy]) required to display [%-*@3 bc] with [%-*@3 style], 
or [C@5 Size(0, 0)] if [%-*@3 bc] is invalid.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:BarcodeToWLines`(const Barcode`&`,const BarcodeTextStyle`&`): Vector<WStr
ing> [* BarcodeToWLines]([@(0.0.255) const] Barcode[@(0.0.255) `&] 
[*@3 bc], [@(0.0.255) const] BarcodeTextStyle[@(0.0.255) `&] [*@3 style] 
[@(0.0.255) `=] BarcodeTextStyle())&]
[s5;:Upp`:`:BarcodeToLines`(const Barcode`&`,const BarcodeTextStyle`&`): Vector<Strin
g> [* BarcodeToLines]([@(0.0.255) const] Barcode[@(0.0.255) `&] [*@3 bc], 
[@(0.0.255) const] BarcodeTextStyle[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] 
BarcodeTextStyle())&]
[s2;%% Renders [%-*@3 bc] using [%-*@3 style] as a vector of individual 
rows without trailing line endings, either as UTF`-32 [C@5 WString] 
lines or UTF`-8 encoded [C@5 String] lines. Returns an empty vector 
if [%-*@3 bc] is invalid.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:BarcodeToWText`(const Barcode`&`,const BarcodeTextStyle`&`): WString 
[* BarcodeToWText]([@(0.0.255) const] Barcode[@(0.0.255) `&] [*@3 bc], 
[@(0.0.255) const] BarcodeTextStyle[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] 
BarcodeTextStyle())&]
[s5;:Upp`:`:BarcodeToText`(const Barcode`&`,const BarcodeTextStyle`&`): String 
[* BarcodeToText]([@(0.0.255) const] Barcode[@(0.0.255) `&] [*@3 bc], 
[@(0.0.255) const] BarcodeTextStyle[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] 
BarcodeTextStyle())&]
[s2;%% Renders [%-*@3 bc] using [%-*@3 style] into a single [C@5 WString] 
or UTF`-8 [C@5 String] with rows joined by [%-*@3 style].eol. Returns 
a void [C@5 WString] or [C@5 String] if [%-*@3 bc] is invalid.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:WriteBarcodeText`(Stream`&`,const Barcode`&`,const BarcodeTextStyle`&`): [@(0.0.255) b
ool] [* WriteBarcodeText](Stream[@(0.0.255) `&] [*@3 out], [@(0.0.255) const] 
Barcode[@(0.0.255) `&] [*@3 bc], [@(0.0.255) const] BarcodeTextStyle[@(0.0.255) `&] 
[*@3 style] [@(0.0.255) `=] BarcodeTextStyle())&]
[s2;%% Writes [%-*@3 bc] encoded as UTF`-8 text lines terminated by 
[%-*@3 style].eol directly to output stream [%-*@3 out]. Returns 
true if [%-*@3 bc] is valid and all bytes were flushed without 
stream errors.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:BarcodeToWText`(const String`&`,Barcode`:`:Symbology`,const BarcodeTextStyle`&`,const String`&`): W
String [* BarcodeToWText]([@(0.0.255) const] String[@(0.0.255) `&] 
[*@3 data], Barcode`::Symbology [*@3 sym] [@(0.0.255) `=] Barcode`::Symbology`::Code128, 
[@(0.0.255) const] BarcodeTextStyle[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] 
BarcodeTextStyle(), [@(0.0.255) const] String[@(0.0.255) `&] [*@3 addon] 
[@(0.0.255) `=] String())&]
[s5;:Upp`:`:BarcodeToText`(const String`&`,Barcode`:`:Symbology`,const BarcodeTextStyle`&`,const String`&`): S
tring [* BarcodeToText]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 data], 
Barcode`::Symbology [*@3 sym] [@(0.0.255) `=] Barcode`::Symbology`::Code128, 
[@(0.0.255) const] BarcodeTextStyle[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] 
BarcodeTextStyle(), [@(0.0.255) const] String[@(0.0.255) `&] [*@3 addon] 
[@(0.0.255) `=] String())&]
[s2;%% Convenience overloads that encode [%-*@3 data] using symbology 
[%-*@3 sym] and optional [%-*@3 addon] and immediately render the 
resulting barcode using [%-*@3 style], returning a void [C@5 WString] 
or [C@5 String] if encoding fails.&]
[s0;%% ]]