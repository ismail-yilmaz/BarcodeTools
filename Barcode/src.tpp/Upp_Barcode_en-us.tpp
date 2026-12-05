topic "Barcode";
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
[ {{10000@(113.42.0) [s0;%% [*@7;4 Barcode]]}}&]
[s0; &]
[s1;:Upp`:`:Barcode: [@(0.0.255)3 class][3  ][*3 Barcode]&]
[s2;%% A `"headless`" linear barcode encoder and SVG generator. It 
encodes EAN`-13, ISBN (ISBN`-10 and ISBN`-13 with optional 2`-digit 
or 5`-digit add`-on codes), and Code 128 (with automatic optimal 
switching across Code Sets A, B, and C) payloads, validates check 
digits, and renders crisp vector SVG output with configurable 
typography and layout.&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Enumerators and Nested Structures]]}}&]
[s3; &]
[s5;:Upp`:`:Barcode`:`:Symbology: [@(0.0.255)3 enum class][3  ][*3 Symbology]&]
[s2;b17;a17;%% Barcode symbology used to encode and format input 
data.&]
[s7;i1120;a17;:Upp`:`:Barcode`:`:Symbology`:`:Ean13:%% [%-*C@3 Ean13]-|Standard 
13`-digit EAN`-13 retail barcode with optional 2`-digit or 5`-digit 
add`-on.&]
[s7;i1120;a17;:Upp`:`:Barcode`:`:Symbology`:`:Isbn:%% [%-*C@3 Isbn]-|Bookland 
ISBN barcode encoded as EAN`-13 ([C@5 978] or [C@5 979] prefix) with 
optional [C@5 ISBN] header and 2`-digit or 5`-digit add`-on.&]
[s7;i1120;a17;:Upp`:`:Barcode`:`:Symbology`:`:Code128:%% [%-*C@3 Code128]-|High`-density
 Code 128 barcode supporting up to [C@5 128] 7`-bit ASCII characters 
(default).&]
[s3; &]
[s4; &]
[s1;:Upp`:`:Barcode`:`:Style: [@(0.0.255)3 struct][3  ][*3 Style]&]
[s2;%% Visual styling parameters shared between [^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode^ B
arcode] SVG generation and BarcodeDraw raster rendering:&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:Style`:`:ink: Color [* ink]&]
[s2;%% Bar and human`-readable text foreground color. Defaults to 
[C@5 Black()].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:Style`:`:paper: Color [* paper]&]
[s2;%% Background fill color. Defaults to [C@5 White()].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:Style`:`:fontface: String [* fontface]&]
[s2;%% SVG [C@5 font`-family] name used for human`-readable text and 
ISBN headers. Defaults to [C@5 `"monospace`"].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:Style`:`:transparent: [@(0.0.255) bool] [* transparent]&]
[s2;%% When true (or when [C paper] is [C@5 Null]), omits the background 
rectangle to produce a transparent backdrop. Defaults to [C@5 false].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:Style`:`:showtext: [@(0.0.255) bool] [* showtext]&]
[s2;%% When true, renders human`-readable digits or characters below 
the bars (and above add`-on bars). Defaults to [C@5 true].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:Style`:`:showheader: [@(0.0.255) bool] [* showheader]&]
[s2;%% When true and symbology is [^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode`:`:Symbology`:`:Isbn^ S
ymbology`::Isbn], renders the formatted [C@5 ISBN] header above 
the bars. Defaults to [C@5 true].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:Style`:`:quietzone: [@(0.0.255) int] [* quietzone]&]
[s2;%% Left and right quiet`-zone margin width in modules, clamped 
to [C@5 10..32]. Defaults to [C@5 11].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:Style`:`:modulesize: [@(0.0.255) int] [* modulesize]&]
[s2;%% Pixel width per module used to compute SVG width and height 
attributes, clamped to [C@5 1..64]. Defaults to [C@5 3].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:Style`:`:pixelsize: [@(0.0.255) int] [* pixelsize]&]
[s2;%% Target SVG width in pixels, clamped to [C@5 1..16384] (height 
is scaled proportionally). When greater than [C@5 0], overrides 
[^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode`:`:Style`:`:modulesize^ m
odulesize]. Defaults to [C@5 0].&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Constructor detail]]}}&]
[s3; &]
[s5;:Upp`:`:Barcode`:`:Barcode`(`): [* Barcode]()&]
[s2;%% Default constructor. Constructs an empty, invalid Barcode 
instance.&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Public Method List]]}}&]
[s3; &]
[s5;:Upp`:`:Barcode`:`:Clear`(`): [@(0.0.255) void] [* Clear]()&]
[s2;%% Clears the encoded payload and resets the object to an invalid 
state.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:EncodeEan13`(const String`&`,const String`&`): [@(0.0.255) bool] 
[* EncodeEan13]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 digits], 
[@(0.0.255) const] String[@(0.0.255) `&] [*@3 addon] [@(0.0.255) `=] 
Null)&]
[s2;%% Encodes [%-*@3 digits] as an EAN`-13 barcode with optional 2`-digit 
or 5`-digit [%-*@3 addon]. Accepts [C@5 12] digits (computing and 
appending the Modulo`-10 check digit) or [C@5 13] digits (verifying 
the check digit), ignoring spaces and hyphens. Returns true on 
success.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:EncodeIsbn`(const String`&`,const String`&`): [@(0.0.255) bool] 
[* EncodeIsbn]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 isbn], [@(0.0.255) const] 
String[@(0.0.255) `&] [*@3 addon] [@(0.0.255) `=] Null)&]
[s2;%% Encodes an ISBN`-10 or ISBN`-13 string [%-*@3 isbn] (with optional 
[C@5 ISBN] prefix and hyphen/space separators) and optional 2`-digit 
or 5`-digit [%-*@3 addon]. Valid ISBN`-10 inputs are automatically 
converted to [C@5 978]`-prefixed ISBN`-13 while preserving hyphenation 
when present. Returns true on success.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:EncodeIsbnParts`(const String`&`,const String`&`,const String`&`,const String`&`,const String`&`): [@(0.0.255) b
ool] [* EncodeIsbnParts]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 prefix], 
[@(0.0.255) const] String[@(0.0.255) `&] [*@3 group], [@(0.0.255) const] 
String[@(0.0.255) `&] [*@3 publisher], [@(0.0.255) const] String[@(0.0.255) `&] 
[*@3 title], [@(0.0.255) const] String[@(0.0.255) `&] [*@3 addon] [@(0.0.255) `=] 
Null)&]
[s2;%% Encodes an ISBN`-13 from its constituent parts ([%-*@3 prefix] 
must be [C@5 `"978`"] or [C@5 `"979`"], totaling [C@5 12] digits across 
[%-*@3 prefix], [%-*@3 group], [%-*@3 publisher], and [%-*@3 title]), 
computing the check digit and formatted hyphenated string, with 
optional 2`-digit or 5`-digit [%-*@3 addon]. Returns true on success.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:EncodeCode128`(const String`&`): [@(0.0.255) bool] 
[* EncodeCode128]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 text])&]
[s2;%% Encodes [%-*@3 text] ([C@5 1] to [C@5 128] 7`-bit ASCII characters) 
in Code 128 using automatic optimal switching across Code Sets 
A, B, and C and Modulo`-103 check symbol calculation. Returns 
true on success.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:Encode`(const String`&`,Symbology`,const String`&`): [@(0.0.255) b
ool] [* Encode]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 data], 
Symbology [*@3 sym] [@(0.0.255) `=] Symbology`::Code128, [@(0.0.255) const] 
String[@(0.0.255) `&] [*@3 addon] [@(0.0.255) `=] Null)&]
[s2;%% Encodes [%-*@3 data] using symbology [%-*@3 sym] and optional 
[%-*@3 addon] ([%-*@3 addon] must be empty when [%-*@3 sym] is [C@5 Symbology`::Code128]).
 Returns true on success.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:IsValid`(`)const: [@(0.0.255) bool] [* IsValid]() 
[@(0.0.255) const]&]
[s2;%% Returns true if the instance holds a valid encoded barcode.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:GetSymbology`(`)const: Symbology [* GetSymbology]() 
[@(0.0.255) const]&]
[s2;%% Returns the active [^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode`:`:Symbology^ S
ymbology] of the encoded barcode.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:GetCode`(`)const: String [* GetCode]() [@(0.0.255) const]&]
[s2;%% Returns the canonical encoded payload (13`-digit EAN/ISBN`-13 
string or raw Code 128 text), or an empty String if invalid.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:GetFormatted`(`)const: String [* GetFormatted]() 
[@(0.0.255) const]&]
[s2;%% Returns the human`-readable formatted text (hyphenated ISBN`-13 
when available, or same as [^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode`:`:GetCode`(`)const^ G
etCode()]).&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:GetAddon`(`)const: String [* GetAddon]() [@(0.0.255) const]&]
[s2;%% Returns the 2`-digit or 5`-digit add`-on string, or an empty 
String if none.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:GetIsbn13`(bool`)const: String [* GetIsbn13]([@(0.0.255) bool] 
[*@3 hyphenated] [@(0.0.255) `=] [@(0.0.255) false]) [@(0.0.255) const]&]
[s2;%% For valid [^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode`:`:Symbology`:`:Isbn^ S
ymbology`::Isbn] barcodes, returns the 13`-digit ISBN (hyphenated 
if [%-*@3 hyphenated] is true); otherwise returns a void String.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:GetIsbn10`(bool`)const: String [* GetIsbn10]([@(0.0.255) bool] 
[*@3 hyphenated] [@(0.0.255) `=] [@(0.0.255) false]) [@(0.0.255) const]&]
[s2;%% For valid [C@5 978]`-prefixed [^topic`:`/`/Barcode`/src`/Upp`_Barcode`_en`-us`#Upp`:`:Barcode`:`:Symbology`:`:Isbn^ S
ymbology`::Isbn] barcodes, converts and returns the 10`-character 
ISBN`-10 (hyphenated if [%-*@3 hyphenated] is true); otherwise 
returns a void String.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:GetModuleSize`(const Style`&`)const: Sizef 
[* GetModuleSize]([@(0.0.255) const] Style[@(0.0.255) `&] [*@3 style] 
[@(0.0.255) `=] Style()) [@(0.0.255) const]&]
[s2;%% Returns the logical barcode dimensions in module units (including 
quiet zones, optional ISBN header, and optional text area) for 
[%-*@3 style].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:WriteSvg`(Stream`&`,const Style`&`)const: [@(0.0.255) bool] 
[* WriteSvg](Stream[@(0.0.255) `&] [*@3 out], [@(0.0.255) const] Style[@(0.0.255) `&] 
[*@3 style] [@(0.0.255) `=] Style()) [@(0.0.255) const]&]
[s2;%% Writes a complete XML/SVG document representing the barcode 
to [%-*@3 out] stream using [%-*@3 style]. Returns true if the barcode 
is valid and all bytes were flushed without stream errors.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:ToSvg`(const Style`&`)const: String [* ToSvg]([@(0.0.255) const] 
Style[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] Style()) [@(0.0.255) const]&]
[s2;%% Renders the barcode as an SVG document in memory using [%-*@3 style], 
returning a void String if invalid.&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Static Helper Methods]]}}&]
[s3; &]
[s5;:Upp`:`:Barcode`:`:NormalizeIsbn`(const String`&`): [@(0.0.255) static] 
String [* NormalizeIsbn]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 s])&]
[s2;%% Strips optional [C@5 ISBN], [C@5 ISBN`-10], or [C@5 ISBN`-13] prefixes, 
hyphens, and whitespace from [%-*@3 s], returning normalized digits 
(with uppercase [C@5 `'X`'] allowed in position 10), or an empty 
String if invalid characters are encountered.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:CalcCheckDigit10`(const String`&`): [@(0.0.255) static] 
[@(0.0.255) int] [* CalcCheckDigit10]([@(0.0.255) const] String[@(0.0.255) `&] 
[*@3 d9])&]
[s2;%% Computes the ISBN`-10 check digit ([C@5 0..10], where [C@5 10] 
represents [C@5 `'X`']) from the first [C@5 9] digits of [%-*@3 d9], 
or returns [C@5 `-1] if invalid.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:CalcCheckDigit13`(const String`&`): [@(0.0.255) static] 
[@(0.0.255) int] [* CalcCheckDigit13]([@(0.0.255) const] String[@(0.0.255) `&] 
[*@3 d12])&]
[s2;%% Computes the EAN`-13 / ISBN`-13 Modulo`-10 check digit ([C@5 0..9]) 
from the first [C@5 12] digits of [%-*@3 d12], or returns [C@5 `-1] 
if invalid.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:IsValidEan13`(const String`&`): [@(0.0.255) static] 
[@(0.0.255) bool] [* IsValidEan13]([@(0.0.255) const] String[@(0.0.255) `&] 
[*@3 s])&]
[s2;%% Returns true if [%-*@3 s] is a [C@5 13]`-digit string with a valid 
EAN`-13 check digit.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:IsValidIsbn10`(const String`&`): [@(0.0.255) static] 
[@(0.0.255) bool] [* IsValidIsbn10]([@(0.0.255) const] String[@(0.0.255) `&] 
[*@3 s])&]
[s2;%% Returns true if [%-*@3 s] normalizes to a valid 10`-character 
ISBN`-10.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:IsValidIsbn13`(const String`&`): [@(0.0.255) static] 
[@(0.0.255) bool] [* IsValidIsbn13]([@(0.0.255) const] String[@(0.0.255) `&] 
[*@3 s])&]
[s2;%% Returns true if [%-*@3 s] normalizes to a valid 13`-digit ISBN`-13 
starting with [C@5 `"978`"] or [C@5 `"979`"].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:Barcode`:`:IsValidIsbn`(const String`&`): [@(0.0.255) static] 
[@(0.0.255) bool] [* IsValidIsbn]([@(0.0.255) const] String[@(0.0.255) `&] 
[*@3 s])&]
[s2;%% Returns true if [%-*@3 s] is either a valid ISBN`-13 or a valid 
ISBN`-10.&]
[s2;%%  a void String on encoding error.]]