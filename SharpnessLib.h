#ifndef _STDIO_H
#define _STDIO_H  

enum{
	PRE_DCTI,
	POST_DCTI,
	POST_DLTI,
};

typedef struct{
	int value1;
	int value2;
	int value3;
}tap7Value;

typedef struct{
	int value1;
	int value2;
	int value3;
	int value4;
	int value5;
	int value6;
}tap13Value;

typedef struct{
	int StartPos;
	int EndPos;
}FilterMode;


void SetModeStartString(CComboBox* ModeStart);
void SetModeEndString(CComboBox* ModeStart,CComboBox* ModeEND);
int GetFilterStartPos(int numStart);
tap7Value Get7FilterRegValue(int ModeStart,int ModeEnd);
tap13Value Get13FilterRegValue(int ModeStart,int ModeEnd);

FilterMode Get7FilterMode(int value1,int value2,int value3);
FilterMode Get13FilterMode(int value1,int value2,int value3,int value4,int value5,int value6);

int ComputeSlope(int X_dist,int Y_dist);
int ComputeX1FromSlope(int slope,int x0,int Y_dist);
int ComputeY1FromSlope(int slope,int y0,int X_dist);

void ShowMessageBox(LPCTSTR lpszFormat, ...);
#endif  