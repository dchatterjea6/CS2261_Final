
//{{BLOCK(foreground)

//======================================================================
//
//	foreground, 256x256@4, 
//	+ palette 256 entries, not compressed
//	+ 238 tiles (t|f|p reduced) not compressed
//	+ regular map (flat), not compressed, 32x32 
//	Total size: 512 + 7616 + 2048 = 10176
//
//	Time-stamp: 2026-05-01, 13:42:09
//	Exported by Cearn's GBA Image Transmogrifier, v0.8.3
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_FOREGROUND_H
#define GRIT_FOREGROUND_H

#define foregroundTilesLen 7616
extern const unsigned short foregroundTiles[3808];

#define foregroundMapLen 2048
extern const unsigned short foregroundMap[1024];

#define foregroundPalLen 512
extern const unsigned short foregroundPal[256];

#endif // GRIT_FOREGROUND_H

//}}BLOCK(foreground)
