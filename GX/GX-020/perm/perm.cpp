#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T;
int q;
int s[300100];
int find(int x,int zp,int ful,int fur){
    
}
void init(int c,int t){
    C=c,T=t;
}
vector<int> perm(int n){
    //find 0;
    int l=0,r=n-1;
    int mid=(l+r)/2;
    while(l<r){
    if(query(l,mid)!=0) r=mid;
    else l=mid+1;
    }
    int zpos=l;
    s[l]=0;
}
/*
The time now is 11:04
I still haven't do any thing
These 3 problem seems so unfinishable to me
purple~black black black
I think that's it,it's the ture end 4 me

It's your time spent on your rose made your rose so important.

QQ ID : LaFanCYC 1852464499

Anyone will read this?May be.

Apologize to my misrable english using.

To be honest,it's no different that I write these words out of the translate block
or in the translate block... 
*/

/*
ji ji fu ji ji ,mu lan dang hu zhi
bu wen ji zhu sheng ,wei wen nv tan xi
wen nv he suo si , wen nv he suo yi
zuo ye jian jun tie ,ke han da dian bing
jun shu shi er juan ,juan juan you ye ming
a ye wu da er ,mu lan wu zhang xiong
yuan wei shi an ma ,cong ci ti ye zheng

dong shi mai jun ma ,xi shi mai an jian
nan shi mai pei tou ,bei shi mai chang bian
dan ci ye niang qu ,mu su huang he bian
bu wen ye niang huan nv sheng 
dan wen huang he liu shui ming jian jian
dan ci huang he qu ,mu zhi hei shan tou
bu wen ye niang huan nv sheng
dan jian yan shan hu qi ming jiu jiu

wan li fu rong ji ,guan shan du ruo fei
shuo qi chuan jing tuo ,han guang zhao tie yi
jiang jun bai zhan si , zhuang shi shi nian gui 
gui lai jian tian zi ,tian zi zuo ming tang
ce xun shi er zhuan ,shang ci bai qian qiang
wen nv he suo yu ,mu lan bu yong shang shu lang
yuan chi qian li zu ,song er huan gu xiang

ye niang wen nv lai ,chu guo xiang fu jiang
a zi wen mei lai ,dang hu li hong zhuang 
xiao di wen zi lai ,mo dao huo huo xiang zhu yang
kai wo dong ge men ,zuo wo xi ge chuang
tuo wo zhan shi pao ,zhuo wo jiu shi chang
dang chuang li yun bing ,dui jing tie hua huang
//zhe ju wang le...
tong xing shi er nian ,bu shi mu lan shi nv lang



xiong tu jiao pu shuo ,ci tu yan mi li
shuang tu bang di zou ,an neng bian wo shi xiong ci
*/