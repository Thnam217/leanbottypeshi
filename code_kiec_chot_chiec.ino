

//doc ki trc khi su dung code sigma nay:
// quay 45 thi de 52 con lai giu nguyen
// ko quay goc be hon 28 do vi code goc quay -28 thi se thanh so am
// ko di khoang duoi 2,5cm/25mm vi code di thang/lui la -25mm
// dung co xoa linh tinh
// nho lui tha
// diem chuan P1,P2,P3 la cac vi tri co dinh robot se tro ve sau khi xu li xong khoi mau, co the thay doi tuy de



#include <Leanbot.h>
#include <Arduino_APDS9960.h>
int ObjRed, ObjGreen, ObjBlue;
int distance;
int target;
String mau;
int line;
int speed;
int test;
// ==================================================
// ĐỌC RGB — GIỮ CÁCH ĐO CỦA BẠN
// ==================================================
void _coreRead(int &r, int &g, int &b, CRGB ledColor)
{
  LbRGB.fillColor(ledColor);
  LbRGB.show();

  while (!APDS.colorAvailable())
    ;

  APDS.readColor(r, g, b);
}
void Obj_readRGB()
{
  int rRed, gGreen, bBlue;
  int rr, gg, bb;

  int originalBrightness = LbRGB.getBrightness();
  LbRGB.setBrightness(255);

  _coreRead(rRed, gg, bb, CRGB::Red);
  _coreRead(rr, gGreen, bb, CRGB::Lime);
  _coreRead(rr, gg, bBlue, CRGB::Blue);
  _coreRead(rr, gg, bb, CRGB::Black);

  LbRGB.setBrightness(originalBrightness);

  ObjRed = rRed - rr;
  ObjGreen = gGreen - gg;
  ObjBlue = bBlue - bb;
}

// ==================================================
// NHẬN DIỆN MÀU
// ==================================================
boolean BasicObj_isRed()
{
  if (ObjRed <= ObjGreen)
    return false;
  if (ObjRed <= ObjBlue)
    return false;
  if (ObjRed <= 3)
    return false;

  return true;
}

boolean BasicObj_isGreen()
{
  if (ObjGreen <= ObjRed)
    return false;
  if (ObjGreen <= ObjBlue)
    return false;
  if (ObjGreen <= 3)
    return false;

  return true;
}

boolean BasicObj_isPurple()
{
  if (ObjBlue <= ObjRed)
    return false;
  if (ObjBlue <= ObjGreen)
    return false;
  if (ObjBlue <= 3)
    return false;

  if (ObjRed <= 0)
    return false;
  if (ObjGreen <= 0)
    return false;

  // Purple: G < 2 × R.
  if ((long)ObjGreen >= 2L * ObjRed)
    return false;

  return true;
}

boolean BasicObj_isBlue()
{
  if (ObjBlue <= ObjRed)
    return false;
  if (ObjBlue <= ObjGreen)
    return false;
  if (ObjBlue <= 3)
    return false;

  if (ObjRed <= 0)
    return false;
  if (ObjGreen <= 0)
    return false;

  // Blue: G >= 2 × R.
  if ((long)ObjGreen < 2L * ObjRed)
    return false;

  return true;
}

// ==================================================
// ĐỌC MÀU VÀ HIỂN THỊ LÊN LED
// ==================================================
String Obj_detectColor()
{
  Obj_readRGB();

  if (BasicObj_isGreen())
  {
    LbRGB.fillColor(CRGB::Green);
    LbRGB.show();
    return "Green";
  }
  else if (BasicObj_isPurple())
  {
    LbRGB.fillColor(CRGB::Purple);
    LbRGB.show();
    return "Purple";
  }
  else if (BasicObj_isBlue())
  {
    LbRGB.fillColor(CRGB::Blue);
    LbRGB.show();
    return "Blue";
  }
  else
  {
    LbRGB.fillColor(CRGB::Red);
    LbRGB.show();
    return "Red";
  }
  LbRGB.fillColor(CRGB(50, 50, 50));
  LbRGB.show();
  return "Unknown";
}

// Describe this function...
void dong()
{
  LbGripper.moveTo(90);
}
void mo()
{
  LbGripper.moveTo(0);
}
void doline(int kc_line)
{
  speed = 2000;
  distance = (kc_line-15);
  followLine();
  LbMotion.stopAndWait();
}
void re_phai(int goc_phai)
{
  LbMotion.runLRrpm(59, -59);
  LbMotion.waitRotationDeg(goc_phai -28);
  LbMotion.stopAndWait();
}
void di_thang(int kc_thang)
{
  LbMotion.runLRrpm(59, 59);
  LbMotion.waitDistanceMm(kc_thang * 10 -15);
  LbMotion.stopAndWait();
}
void di_lui(int kc_thang)
{
  LbMotion.runLRrpm(-59, -59);
  LbMotion.waitDistanceMm(kc_thang * 10 -15);
  LbMotion.stopAndWait();
}

void re_trai(int goc_trai)
{
  LbMotion.runLRrpm(-59, 59);
  LbMotion.waitRotationDeg(goc_trai - 28);
  LbMotion.stopAndWait();
}

// Describe this function...
void runFollowLine()
{
  LbIRLine.read();
  line = LbIRLine.value();
  LbIRLine.displayOnRGB(0x00ff00);
  switch (line)
  {
  case 4:
  case 14:
  case 12:
  case 8:
    LbMotion.runLR(speed / 2, speed);
    break;

  case 2:
  case 7:
  case 3:
  case 1:
    LbMotion.runLR(speed, speed / 2);
    break;

  case 9:
  case 13:
  case 11:
  case 10:
  case 5:
    test = 123;
    break;

  default:
    LbMotion.runLR(speed, speed);
  }
}
void check()
{
  LbIRLine.read();
  line = LbIRLine.value();
  LbIRLine.displayOnRGB(0x00ff00);
  switch (line)
  {
  case 4:
  case 14:
  case 12:
  case 8:
    LbMotion.runLR(speed / 2, speed);
    break;

  case 2:
  case 7:
  case 3:
  case 1:
    LbMotion.runLR(speed, speed / 2);
    break;

  case 9:
  case 13:
  case 11:
  case 10:
  case 5:
    test = 123;
    break;

  default:
    LbMotion.runLR(speed, speed);
  }
}
// Describe this function...
void followLineCarefully()
{
  for (int count = 0; count < 10; count++)
  {
    runFollowLine();
    if (LbIRLine.isBlackDetected())
    {
      break;
    }
    LbMotion.waitDistanceMm(1);
  }
}
void followLine()
{
  target = LbMotion.getDistanceMm() + distance;
  followLineCarefully();
  while (LbIRLine.isBlackDetected())
  {
    followLineCarefully();
    if ((LbMotion.getDistanceMm() > target))
    {
      if ((LbIRLine.value() == 6))
      {
        break;
      }
    }
    LbMotion.waitDistanceMm(1);
  }
}

void den_1()
{
    di_thang(24);
    
  mau = Obj_detectColor();
  LbDelay(500);
}

void xu_ly_1()
{
    if (mau == "Blue")
    {
        
        di_thang(9);
        di_lui(19);

        
        
    }

    else if (mau == "Green")
    {
        di_thang(9);
        di_lui(19);
    }

    else if (mau == "Purple")
    {
        di_thang(9);
        di_lui(19);
    }

    else
    {
        // Red / Yellow / Mystery
        dong();

        di_lui(9);
        
    }
}

void den_2()
{

    
    di_thang(9);
   
    

  mau = Obj_detectColor();
  LbDelay(500);
}

void xu_ly_2()
{

  if (mau == "Purple")
  {
      di_thang(9);
        di_lui(19);

  }
  else if (mau == "Green")
  {

        di_thang(9);
        di_lui(19);

    
  }

  else if (mau == "Blue")
  {
        di_thang(9);
        di_lui(19);
        
        
  }

  else
  {
    // RED / YELLOW / MYSTERY - F3
    // Gap khoi o nhiem va dua ve CRL


    dong();
    di_lui(9);

  }
}
void den_3()
{
   
    di_thang(9);

  mau = Obj_detectColor();
  LbDelay(500);
}
void xu_ly_3()
{

  if (mau == "Purple")
  {
    di_thang(6);
    di_lui(15);

  }

  else if (mau == "Green")
  {
    di_thang(6);
    di_lui(15);


  }

  else if (mau == "Blue")
  {
    di_thang(6);
    di_lui(15);

  }

  else
  {
    // RED / YELLOW / MYSTERY
    // Gap khoi o nhiem dua ve CRL

    dong();  
    di_lui(9);
    
  }
}



void setup()
{
  Leanbot.begin(); // initialize Leanbot
  LbIRLine.doManualCalibration(TB1A);
  APDS.begin();
  LbDelay(100);
}

void loop()
{
  
  den_1();
  

  LbMission.end();
}