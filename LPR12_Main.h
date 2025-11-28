#ifndef LPR12_MainH
#define LPR12_MainH

#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>

class TMainForm1 : public TForm
{
__published:
    TButton *btnExit;

    TPageControl *PageControl1;
    TTabSheet *TabSheet1;
    TTabSheet *TabSheet2;
    TTabSheet *TabSheet3;
    TTabSheet *TabSheet4;
    TTabSheet *TabSheet5;
    TTabSheet *TabSheet6;

    TButton *btnDrawPen;
    TImage  *imgPixelPen;
    TRadioGroup *rgDrawMode;
    TButton *btnDrawPixel;
    TButton *btnClearPixelPen;

    TButton *btnShowShapes;
    TImage  *imgShapes;

    TButton *btnShowLineStyles;
    TImage  *imgLineStyles;

    TButton *btnDrawSine;
    TImage  *imgSinePen;
    TImage  *imgSinePixels;

    TButton *btnToggleAnimation;
    TImage  *imgAnimation;
    TTimer  *tmrAnimation;

    TRadioGroup *rgPenMode;
    TRadioGroup *rgBrushStyle;
    TRadioGroup *rgFigureAction;
    TImage  *imgPenBrush;
    TButton *btnClearPenBrush;

    void __fastcall btnDrawPixelClick(TObject *Sender);
    void __fastcall btnDrawPenClick(TObject *Sender);
    void __fastcall imgPixelPenMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall imgPixelPenMouseMove(TObject *Sender,
        TShiftState Shift, int X, int Y);
    void __fastcall imgPixelPenMouseUp(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall btnClearPixelPenClick(TObject *Sender);

    void __fastcall btnShowShapesClick(TObject *Sender);
    void __fastcall btnShowLineStylesClick(TObject *Sender);
    void __fastcall btnDrawSineClick(TObject *Sender);

    void __fastcall FormCreate(TObject *Sender);
    void __fastcall tmrAnimationTimer(TObject *Sender);
    void __fastcall btnToggleAnimationClick(TObject *Sender);

    void __fastcall btnClearPenBrushClick(TObject *Sender);
    void __fastcall imgPenBrushMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall imgPenBrushMouseMove(TObject *Sender,
        TShiftState Shift, int X, int Y);
    void __fastcall imgPenBrushMouseUp(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y);

    void __fastcall btnExitClick(TObject *Sender);

public:
    __fastcall TMainForm1(TComponent* Owner);
    void __fastcall Draw();
};

extern PACKAGE TMainForm1 *MainForm1;

#endif

