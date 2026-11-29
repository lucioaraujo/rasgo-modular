// O texto da caixa do valor (src/ui/ValueTip.hpp), com a locale pt_BR ligada:
// o LC_NUMERIC não pode entrar no número.
#include "ui/ValueTip.hpp"
#include <cstdio>
#include <clocale>
int main(){ std::setlocale(LC_ALL,"pt_BR.UTF-8"); using rasgo::ui::valueTip; int f=0; auto c=[&](std::string a,const char*b){ if(a!=b){std::printf("FALHOU %s != %s\n",a.c_str(),b);++f;} };
 c(valueTip(15485.4f,20,20000,"Hz",true),"15485 Hz"); c(valueTip(1.85f,0.001f,10,"s",true),"1,85 s"); c(valueTip(1.85f,0.001f,10,"s",false),"1.85 s");
 c(valueTip(0.27f,-1,1,"",true),"+27 %"); c(valueTip(-0.35f,-1,1,"",true),"\xe2\x88\x92""35 %"); c(valueTip(0,-1,1,"",true),"0 %"); c(valueTip(0.001f,-1,1,"",true),"0 %");
 c(valueTip(3,0,7,"",true),"3"); c(valueTip(-12.34f,-100,100,"cent",true),"\xe2\x88\x92""12,3 cent"); c(valueTip(0.004f,0.001f,10,"s",false),"0.004 s"); c(valueTip(-1.5f,-2,2,"",false),"\xe2\x88\x92""1.50");
 std::printf(f?"%d falhas\n":"texto do valor: ok\n",f); return f; }
