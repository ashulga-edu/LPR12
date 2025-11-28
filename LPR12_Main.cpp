#include <vcl.h>
#pragma hdrstop

#include "LPR12_Main.h"
#include <math.h>
#include <stdlib.h>
#include <System.SysUtils.hpp>
#include <Vcl.Dialogs.hpp>

#pragma package(smart_init)
#pragma resource "*.dfm"

TMainForm1 *MainForm1;

short int num   = 0;
short int H     = 30;
short int Xpos  = 2 * H;
short int Ypos  = 120;
short int Hmen  = 30;
short int Rhead = 10;
short int Rhead2 = Rhead / 2;
short int revers = 1;
short int L      = H * 1.41;

int  dragStartX = 0;
int  dragStartY = 0;
int  dragLastX  = 0;
int  dragLastY  = 0;
bool dragActive = false;

int  lineStartX = 0;
int  lineStartY = 0;
int  lineLastX  = 0;
int  lineLastY  = 0;
bool lineDragging = false;

__fastcall TMainForm1::TMainForm1(TComponent* Owner)
    : TForm(Owner)
{
}

void __fastcall TMainForm1::btnDrawPixelClick(TObject *Sender)
{
    try
    {
        int a, i, px, py, cx, cy;
        const float pi = 3.141563f;

        a  = 100;
        cx = imgPixelPen->Width  / 2;
        cy = imgPixelPen->Height / 2;

        for (i = 0; i <= 180; i++)
        {
            px = (int)(a * pow(cos(2 * pi * i / 180), 3));
            py = (int)(a * pow(sin(2 * pi * i / 180), 3));
            imgPixelPen->Canvas->Pixels[cx + px][cy + py] = clBlue;
        }
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при малюванні пікселями: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при малюванні пікселями.");
    }
}

void __fastcall TMainForm1::btnDrawPenClick(TObject *Sender)
{
    try
    {
        int a, i, px, py, cx, cy;
        const float pi = 3.141563f;

        a  = 100;
        cx = imgPixelPen->Width  / 2;
        cy = imgPixelPen->Height / 2;

        imgPixelPen->Canvas->MoveTo(cx, cy);
        imgPixelPen->Canvas->Pen->Color = clRed;

        for (i = 0; i <= 180; i++)
        {
            px = (int)(a * pow(cos(2 * pi * i / 180), 3));
            py = (int)(a * pow(sin(2 * pi * i / 180), 3));
            imgPixelPen->Canvas->LineTo(cx + px, cy + py);
        }
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при малюванні пером: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при малюванні пером.");
    }
}

void __fastcall TMainForm1::imgPixelPenMouseDown(TObject *Sender,
    TMouseButton Button, TShiftState Shift, int X, int Y)
{
    try
    {
        lineDragging = false;

        if (rgDrawMode->ItemIndex == 0) // Точки
        {
            lineDragging = true;
            lineLastX = X;
            lineLastY = Y;
            imgPixelPen->Canvas->Pen->Mode = pmCopy;
            imgPixelPen->Canvas->Pixels[X][Y] = clBlue;
        }
        else // Відрізки
        {
            lineDragging = true;
            lineStartX = X;
            lineStartY = Y;
            lineLastX  = X;
            lineLastY  = Y;

            imgPixelPen->Canvas->Pen->Mode   = pmNotXor;
            imgPixelPen->Canvas->Brush->Style = bsClear;
            imgPixelPen->Canvas->Pen->Color  = clBlack;
        }
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при натисканні в полі малювання: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при натисканні в полі малювання.");
    }
}

void __fastcall TMainForm1::imgPixelPenMouseMove(TObject *Sender,
    TShiftState Shift, int X, int Y)
{
    try
    {
        if (!lineDragging)
            return;

        if (rgDrawMode->ItemIndex == 0) // Точки
        {
            imgPixelPen->Canvas->Pen->Mode = pmCopy;
            imgPixelPen->Canvas->Pixels[X][Y] = clBlue;
            lineLastX = X;
            lineLastY = Y;
        }
        else // Відрізки, резинка
        {
            TCanvas *c = imgPixelPen->Canvas;

            c->MoveTo(lineStartX, lineStartY);
            c->LineTo(lineLastX,  lineLastY); // стерти попередню

            lineLastX = X;
            lineLastY = Y;

            c->MoveTo(lineStartX, lineStartY);
            c->LineTo(lineLastX,  lineLastY); // намалювати нову
        }
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при русі миші в полі малювання: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при русі миші в полі малювання.");
    }
}

void __fastcall TMainForm1::imgPixelPenMouseUp(TObject *Sender,
    TMouseButton Button, TShiftState Shift, int X, int Y)
{
    try
    {
        if (!lineDragging)
            return;

        if (rgDrawMode->ItemIndex == 1) // Відрізки
        {
            TCanvas *c = imgPixelPen->Canvas;

            c->MoveTo(lineStartX, lineStartY);
            c->LineTo(lineLastX,  lineLastY); // стерти резинку

            c->Pen->Mode  = pmCopy;
            c->Pen->Color = clRed;

            c->MoveTo(lineStartX, lineStartY);
            c->LineTo(X, Y); // фінальний відрізок
        }

        lineDragging = false;
        imgPixelPen->Canvas->Pen->Mode = pmCopy;
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при відпусканні миші в полі малювання: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при відпусканні миші в полі малювання.");
    }
}

void __fastcall TMainForm1::btnClearPixelPenClick(TObject *Sender)
{
    try
    {
        lineDragging = false;
        imgPixelPen->Canvas->Pen->Mode = pmCopy;
        imgPixelPen->Canvas->Brush->Style = bsSolid;
        imgPixelPen->Canvas->Brush->Color = clWhite;
        imgPixelPen->Canvas->FillRect(
            Rect(0, 0, imgPixelPen->Width, imgPixelPen->Height));
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при очищенні: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при очищенні.");
    }
}

void __fastcall TMainForm1::btnShowShapesClick(TObject *Sender)
{
    try
    {
        imgShapes->Canvas->Font->Style << fsBold;

        imgShapes->Canvas->Arc(10, 10, 90, 90, 90, 50, 10, 50);
        imgShapes->Canvas->TextOut(40, 60, "Arc");

        imgShapes->Canvas->Chord(110, 10, 190, 90, 190, 50, 110, 50);
        imgShapes->Canvas->TextOut(135, 60, "Chord");

        imgShapes->Canvas->Ellipse(210, 10, 290, 50);
        imgShapes->Canvas->TextOut(230, 60, "Ellipse");

        imgShapes->Canvas->Pie(310, 10, 390, 90, 390, 30, 310, 30);
        imgShapes->Canvas->TextOut(340, 60, "Pie");

        TPoint points[5];
        points[0] = Point(30, 150);
        points[1] = Point(40, 130);
        points[2] = Point(50, 140);
        points[3] = Point(60, 130);
        points[4] = Point(70, 150);

        imgShapes->Canvas->Polygon(points, 4);
        imgShapes->Canvas->TextOut(30, 170, "Polygon");

        for (int i = 0; i < 5; i++)
            points[i].x += 100;

        imgShapes->Canvas->Polyline(points, 4);
        imgShapes->Canvas->TextOut(130, 170, "Polyline");

        imgShapes->Canvas->Rectangle(230, 120, 280, 160);
        imgShapes->Canvas->TextOut(230, 170, "Rectangle");

        imgShapes->Canvas->RoundRect(330, 120, 380, 160, 20, 20);
        imgShapes->Canvas->TextOut(325, 170, "RoundRect");
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при малюванні фігур: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при малюванні фігур.");
    }
}

void __fastcall TMainForm1::btnShowLineStylesClick(TObject *Sender)
{
    try
    {
        for (int i = 1; i < 8; i++)
        {
            imgLineStyles->Canvas->Pen->Style = TPenStyle(i - 1);
            imgLineStyles->Canvas->MoveTo(0, i * 15);
            imgLineStyles->Canvas->LineTo(imgLineStyles->Width, i * 15);
        }
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при показі стилів ліній: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при показі стилів ліній.");
    }
}

void __fastcall TMainForm1::btnDrawSineClick(TObject *Sender)
{
    try
    {
        const float Pi = 3.14159f;
        float X, Y;
        int PX, PY;

        imgSinePen->Canvas->MoveTo(0, imgSinePen->Height / 2);

        for (PX = 0; PX <= imgSinePixels->Width; PX++)
        {
            X = PX * 4 * Pi / imgSinePixels->Width;
            Y = sin(X);
            PY = imgSinePixels->Height - (Y + 1) * imgSinePixels->Height / 2;

            imgSinePixels->Canvas->Pixels[PX][PY] = clBlack;
            imgSinePen->Canvas->LineTo(PX, PY);
        }
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при малюванні синусоїди: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при малюванні синусоїди.");
    }
}

void __fastcall TMainForm1::Draw()
{
    try
    {
        short int Yhead;

        switch (num)
        {
            case 0:
                Yhead = Ypos - H - Hmen;

                imgAnimation->Canvas->MoveTo(Xpos - H, Ypos);
                imgAnimation->Canvas->LineTo(Xpos, Ypos - H);
                imgAnimation->Canvas->LineTo(Xpos + H, Ypos);

                imgAnimation->Canvas->MoveTo(Xpos, Ypos - H);
                imgAnimation->Canvas->LineTo(Xpos, Yhead);

                imgAnimation->Canvas->MoveTo(Xpos + revers * H, Yhead - H);
                imgAnimation->Canvas->LineTo(Xpos, Yhead + 4);

                imgAnimation->Canvas->Ellipse(
                    Xpos + revers * H - Rhead2,
                    Yhead - H - Rhead2,
                    Xpos + revers * H + Rhead2,
                    Yhead - H + Rhead2);

                imgAnimation->Canvas->LineTo(Xpos + revers * H, Yhead + H);

                imgAnimation->Canvas->Ellipse(
                    Xpos + revers * H - Rhead2,
                    Yhead + H - Rhead2,
                    Xpos + revers * H + Rhead2,
                    Yhead + H + Rhead2);

                imgAnimation->Canvas->Ellipse(
                    Xpos - Rhead,
                    Yhead,
                    Xpos + Rhead,
                    Yhead - 2 * Rhead);

                imgAnimation->Canvas->Rectangle(
                    Xpos - Rhead,
                    Yhead - 2 * Rhead - 1,
                    Xpos + Rhead,
                    Yhead - 2 * Rhead - 4);
                break;

            case 1:
                Yhead = Ypos - L - Hmen;

                imgAnimation->Canvas->MoveTo(Xpos, Ypos);
                imgAnimation->Canvas->LineTo(Xpos, Yhead);

                imgAnimation->Canvas->MoveTo(Xpos, Yhead + 4);
                imgAnimation->Canvas->LineTo(Xpos + revers * L, Yhead + 4);

                imgAnimation->Canvas->Ellipse(
                    Xpos + revers * L - Rhead2,
                    Yhead + 4 - Rhead2,
                    Xpos + revers * L + Rhead2,
                    Yhead + 4 + Rhead2);

                imgAnimation->Canvas->Ellipse(
                    Xpos - Rhead,
                    Yhead,
                    Xpos + Rhead,
                    Yhead - 2 * Rhead);

                imgAnimation->Canvas->Rectangle(
                    Xpos - H / 2,
                    Yhead - 2 * Rhead - 1,
                    Xpos + H / 2,
                    Yhead - 2 * Rhead - 4);
                break;
        }
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при промальовці фігури: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при промальовці фігури.");
    }
}

void __fastcall TMainForm1::FormCreate(TObject *Sender)
{
    try
    {
        imgPixelPen->Picture->Bitmap->SetSize(imgPixelPen->Width, imgPixelPen->Height);
        imgPixelPen->Canvas->Brush->Style = bsSolid;
        imgPixelPen->Canvas->Brush->Color = clWhite;
        imgPixelPen->Canvas->FillRect(Rect(0, 0, imgPixelPen->Width, imgPixelPen->Height));

        imgShapes->Picture->Bitmap->SetSize(imgShapes->Width, imgShapes->Height);
        imgShapes->Canvas->Brush->Style = bsSolid;
        imgShapes->Canvas->Brush->Color = clWhite;
        imgShapes->Canvas->FillRect(Rect(0, 0, imgShapes->Width, imgShapes->Height));

        imgLineStyles->Picture->Bitmap->SetSize(imgLineStyles->Width, imgLineStyles->Height);
        imgLineStyles->Canvas->Brush->Style = bsSolid;
        imgLineStyles->Canvas->Brush->Color = clWhite;
        imgLineStyles->Canvas->FillRect(Rect(0, 0, imgLineStyles->Width, imgLineStyles->Height));

        imgSinePixels->Picture->Bitmap->SetSize(imgSinePixels->Width, imgSinePixels->Height);
        imgSinePixels->Canvas->Brush->Style = bsSolid;
        imgSinePixels->Canvas->Brush->Color = clWhite;
        imgSinePixels->Canvas->FillRect(Rect(0, 0, imgSinePixels->Width, imgSinePixels->Height));

        imgSinePen->Picture->Bitmap->SetSize(imgSinePen->Width, imgSinePen->Height);
        imgSinePen->Canvas->Brush->Style = bsSolid;
        imgSinePen->Canvas->Brush->Color = clWhite;
        imgSinePen->Canvas->FillRect(Rect(0, 0, imgSinePen->Width, imgSinePen->Height));

        imgAnimation->Picture->Bitmap->SetSize(imgAnimation->Width, imgAnimation->Height);
        imgAnimation->Canvas->Brush->Style = bsSolid;
        imgAnimation->Canvas->Brush->Color = clWhite;
        imgAnimation->Canvas->FillRect(Rect(0, 0, imgAnimation->Width, imgAnimation->Height));

        imgPenBrush->Picture->Bitmap->SetSize(imgPenBrush->Width, imgPenBrush->Height);
        imgPenBrush->Canvas->Brush->Style = bsSolid;
        imgPenBrush->Canvas->Brush->Color = clWhite;
        imgPenBrush->Canvas->FillRect(Rect(0, 0, imgPenBrush->Width, imgPenBrush->Height));

        imgAnimation->Canvas->MoveTo(0, Ypos + 3);
        imgAnimation->Canvas->Pen->Width = 4;
        imgAnimation->Canvas->LineTo(imgAnimation->ClientWidth, Ypos + 3);
        imgAnimation->Canvas->Pen->Width = 1;
        imgAnimation->Canvas->Pen->Mode  = pmNotXor;
        Draw();
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при ініціалізації форми: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при ініціалізації форми.");
    }
}

void __fastcall TMainForm1::tmrAnimationTimer(TObject *Sender)
{
    try
    {
        Draw();

        if ((Xpos >= imgAnimation->Width - H) || (Xpos <= H))
            revers = -revers;

        Xpos = Xpos + revers * H;
        num  = 1 - num;

        Draw();
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка в анімації: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка в анімації.");
    }
}

void __fastcall TMainForm1::btnToggleAnimationClick(TObject *Sender)
{
    try
    {
        tmrAnimation->Enabled = !tmrAnimation->Enabled;
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при зміні стану анімації: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при зміні стану анімації.");
    }
}

void __fastcall TMainForm1::btnClearPenBrushClick(TObject *Sender)
{
    try
    {
        dragActive = false;
        imgPenBrush->Canvas->Pen->Mode = pmCopy;
        imgPenBrush->Canvas->Brush->Style = bsSolid;
        imgPenBrush->Canvas->Brush->Color = clWhite;
        imgPenBrush->Canvas->FillRect(
            Rect(0, 0, imgPenBrush->Width, imgPenBrush->Height));
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при очищенні полотна: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при очищенні полотна.");
    }
}

void __fastcall TMainForm1::imgPenBrushMouseDown(TObject *Sender,
    TMouseButton Button, TShiftState Shift, int X, int Y)
{
    try
    {
        dragActive = false;

        if (rgFigureAction->ItemIndex == 0 || rgFigureAction->ItemIndex == 1)
        {
            dragStartX = X;
            dragStartY = Y;
            dragLastX  = X;
            dragLastY  = Y;
            dragActive = true;

            imgPenBrush->Canvas->Pen->Mode = pmNotXor;
            imgPenBrush->Canvas->Brush->Style = bsClear;
            imgPenBrush->Canvas->Pen->Color = clBlack;
        }
        else if (rgFigureAction->ItemIndex == 2)
        {
            switch (rgPenMode->ItemIndex)
            {
                case 0: imgPenBrush->Canvas->Pen->Mode = pmCopy;   break;
                case 1: imgPenBrush->Canvas->Pen->Mode = pmXor;    break;
                case 2: imgPenBrush->Canvas->Pen->Mode = pmNotXor; break;
            }
            imgPenBrush->Canvas->Font->Color = clGreen;
            imgPenBrush->Canvas->TextOut(X, Y, L"Графіка в C++ Builder");
        }
        else if (rgFigureAction->ItemIndex == 3)
        {
            switch (rgPenMode->ItemIndex)
            {
                case 0: imgPenBrush->Canvas->Pen->Mode = pmCopy;   break;
                case 1: imgPenBrush->Canvas->Pen->Mode = pmXor;    break;
                case 2: imgPenBrush->Canvas->Pen->Mode = pmNotXor; break;
            }
            imgPenBrush->Canvas->Brush->Color = clYellow;
            imgPenBrush->Canvas->FloodFill(X, Y, clWhite, fsSurface);
        }
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при натисканні мишею: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при натисканні мишею.");
    }
}

void __fastcall TMainForm1::imgPenBrushMouseMove(TObject *Sender,
    TShiftState Shift, int X, int Y)
{
    try
    {
        if (!dragActive)
            return;

        TCanvas *c = imgPenBrush->Canvas;

        int leftPrev   = (dragStartX < dragLastX) ? dragStartX : dragLastX;
        int topPrev    = (dragStartY < dragLastY) ? dragStartY : dragLastY;
        int rightPrev  = (dragStartX > dragLastX) ? dragStartX : dragLastX;
        int bottomPrev = (dragStartY > dragLastY) ? dragStartY : dragLastY;

        if (rgFigureAction->ItemIndex == 0)
            c->Rectangle(leftPrev, topPrev, rightPrev, bottomPrev);
        else if (rgFigureAction->ItemIndex == 1)
            c->Ellipse(leftPrev, topPrev, rightPrev, bottomPrev);

        dragLastX = X;
        dragLastY = Y;

        int left   = (dragStartX < dragLastX) ? dragStartX : dragLastX;
        int top    = (dragStartY < dragLastY) ? dragStartY : dragLastY;
        int right  = (dragStartX > dragLastX) ? dragStartX : dragLastX;
        int bottom = (dragStartY > dragLastY) ? dragStartY : dragLastY;

        if (rgFigureAction->ItemIndex == 0)
            c->Rectangle(left, top, right, bottom);
        else if (rgFigureAction->ItemIndex == 1)
            c->Ellipse(left, top, right, bottom);
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при русі миші: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при русі миші.");
    }
}

void __fastcall TMainForm1::imgPenBrushMouseUp(TObject *Sender,
    TMouseButton Button, TShiftState Shift, int X, int Y)
{
    try
    {
        if (!dragActive)
            return;

        TCanvas *c = imgPenBrush->Canvas;

        int leftPrev   = (dragStartX < dragLastX) ? dragStartX : dragLastX;
        int topPrev    = (dragStartY < dragLastY) ? dragStartY : dragLastY;
        int rightPrev  = (dragStartX > dragLastX) ? dragStartX : dragLastX;
        int bottomPrev = (dragStartY > dragLastY) ? dragStartY : dragLastY;

        if (rgFigureAction->ItemIndex == 0)
            c->Rectangle(leftPrev, topPrev, rightPrev, bottomPrev);
        else if (rgFigureAction->ItemIndex == 1)
            c->Ellipse(leftPrev, topPrev, rightPrev, bottomPrev);

        dragActive = false;

        switch (rgPenMode->ItemIndex)
        {
            case 0: c->Pen->Mode = pmCopy;   break;
            case 1: c->Pen->Mode = pmXor;    break;
            case 2: c->Pen->Mode = pmNotXor; break;
        }

        switch (rgBrushStyle->ItemIndex)
        {
            case 0: c->Brush->Style = bsSolid;     break;
            case 1: c->Brush->Style = bsCross;     break;
            case 2: c->Brush->Style = bsDiagCross; break;
            case 3: c->Brush->Style = bsVertical;  break;
        }

        c->Brush->Color = clOlive;
        c->Pen->Color   = clGreen;

        int left   = (dragStartX < X) ? dragStartX : X;
        int top    = (dragStartY < Y) ? dragStartY : Y;
        int right  = (dragStartX > X) ? dragStartX : X;
        int bottom = (dragStartY > Y) ? dragStartY : Y;

        if (rgFigureAction->ItemIndex == 0)
            c->Rectangle(left, top, right, bottom);
        else if (rgFigureAction->ItemIndex == 1)
            c->Ellipse(left, top, right, bottom);
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при відпусканні миші: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при відпусканні миші.");
    }
}

void __fastcall TMainForm1::btnExitClick(TObject *Sender)
{
    try
    {
        Close();
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка при закритті форми: " + e.Message);
    }
    catch (...)
    {
        ShowMessage(L"Невідома помилка при закритті форми.");
    }
}

