
//{{BLOCK(map)

//======================================================================
//
//	map, 256x512@4, 
//	+ palette 256 entries, not compressed
//	+ 14 tiles (t|f|p reduced) not compressed
//	+ regular map (flat), not compressed, 32x64 
//	Total size: 512 + 448 + 4096 = 5056
//
//	Time-stamp: 2026-03-31, 23:59:31
//	Exported by Cearn's GBA Image Transmogrifier, v0.8.3
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_MAP_H
#define GRIT_MAP_H

#define mapTilesLen 448
extern const unsigned short mapTiles[224];

#define mapMapLen 4096
extern const unsigned short mapMap[2048];

#define mapPalLen 512
extern const unsigned short mapPal[256];

#endif // GRIT_MAP_H

//}}BLOCK(map)
