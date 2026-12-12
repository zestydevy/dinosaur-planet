.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword WallCrawler_ctor
.dword WallCrawler_dtor

# export table
/*0*/ .dword WallCrawler_obj_Setup
/*1*/ .dword WallCrawler_obj_Control
/*2*/ .dword WallCrawler_obj_Update
/*3*/ .dword WallCrawler_obj_Print
/*4*/ .dword WallCrawler_obj_Free
/*5*/ .dword WallCrawler_obj_GetModelFlags
/*6*/ .dword WallCrawler_obj_GetDataSize
/*7*/ .dword WallCrawler_baddie_GetState
/*8*/ .dword WallCrawler_baddie_SendMessage
