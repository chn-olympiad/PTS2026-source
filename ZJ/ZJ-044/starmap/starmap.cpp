#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define ve vector
#define pb push_back
#define su(x,y) ((x)>(y)?us[y][x]:us[x][y])
const int xn=505;
int cc;
void init(int c, int t){cc=c;return;}
bool us[xn][xn];int f,li[xn],pl[xn];
int P;
void wk(ve<int>A){
    if(!P)return;invert(A),P--;
}
void fli(int x,int y){
    if(x>y)swap(x,y);us[x][y]=(!us[x][y]);
}
void wk1(int o,int i,int s,int k){
    int ki=0;
    for(int g=1;g<=s;g++)if(g!=o&&g!=i)pl[++ki]=g;
    {
    ve<int>A;A.pb(o);
    for(int g=1;g<=k-1;g++)A.pb(pl[g]);
    wk(A);
    }
    {
    ve<int>A;A.pb(i);
    for(int g=1;g<=k-1;g++)A.pb(pl[g]);
    wk(A);
    }
    for(int g=1;g<=k-2;g++){
        {
            ve<int>A;A.pb(o);
            for(int h=1;h<=k;h++)if(A.size()<k&&h!=g)A.pb(pl[h]);
            wk(A);
        }
        {
            ve<int>A;A.pb(i);
            for(int h=1;h<=k;h++)if(A.size()<k&&h!=g)A.pb(pl[h]);
            wk(A);
        }
    }
    fli(o,pl[k-1]),fli(i,pl[k-1]);
}
void wk2(int a,int b,int c,int d,int s,int k){
    int ki=0;
    for(int g=1;g<=s;g++)if(g!=a&&g!=b&&g!=c&&g!=d)pl[++ki]=g;
    {
    ve<int>A;A.pb(a),A.pb(b);
    for(int h=1;h<=k-2;h++)A.pb(pl[h]);
    wk(A);
    }
    {
    ve<int>A;A.pb(b),A.pb(c);
    for(int h=1;h<=k-2;h++)A.pb(pl[h]);
    wk(A);
    }
    {
    ve<int>A;A.pb(c),A.pb(d);
    for(int h=1;h<=k-2;h++)A.pb(pl[h]);
    wk(A);
    }
    {
    ve<int>A;A.pb(d),A.pb(a);
    for(int h=1;h<=k-2;h++)A.pb(pl[h]);
    wk(A);
    }
    fli(a,b),fli(b,c),fli(c,d),fli(d,a);
}
void starmap(int s,int d,int k,int p,ve<int> u,ve<int>v){
    for(int g=1;g<s;g++)for(int h=g+1;h<=s;h++)us[g][h]=1;
    for(int g=0;g<d;g++)us[u[g]][v[g]]=(!us[u[g]][v[g]]);
    f=s*(s-1)/2-d;for(int g=1;g<=s;g++)li[g]=0;
    for(int g=1;g<s;g++)for(int h=g+1;h<=s;h++)if(us[g][h])li[g]++,li[h]++;
    if(k%2==0){
        if(k%4==2){
            report(s*(s-1)/2);
        }
        else{
            report(s*(s-1)/2-f%2);
            if(f%2)us[1][2]=(!us[1][2]);
        }
    }
    else{
        if(k%4==3){
            int kk=0;
            for(int g=1;g<=s;g++)kk+=li[g]%2;
            report(s*(s-1)/2-kk/2);
            int kt=0,ki=0;
            for(int g=1;g<=s;g++)if(li[g]%2){
                ki^=1;
                if(ki==0)us[kt][g]=(!us[kt][g]);
                kt=g;
            }
        }
        else{
            int kk=0;
            for(int g=1;g<=s;g++)kk+=li[g]%2;
            kk/=2;
            if(kk%2!=f%2){
                if(!kk){
                    kk+=3;
                    us[1][2]=(!us[1][2]);
                    us[1][3]=(!us[1][3]);
                    us[2][3]=(!us[2][3]);
                }
                else{
                    kk++;
                    int kt=0,ki=0,kl=0;
                    for(int g=1;g<=s;g++)if(li[g]%2){
                        ki^=1;
                        if(ki==0)us[kt][g]=(!us[kt][g]);
                        kl=kt,kt=g;
                    }
                    int kp=0;
                    if(kl!=1&&kt!=1)kp=1;
                    if(kl!=2&&kt!=2)kp=2;
                    if(kl!=3&&kt!=3)kp=3;
                    if(kl>kp)swap(kl,kp);
                    if(ki>kl)swap(ki,kl);
                    us[ki][kl]=(!us[ki][kl]);
                    us[kl][kp]=(!us[kl][kp]);
                    us[ki][kp]=(!us[ki][kp]);
                }
            }
            else{
                int kt=0,ki=0;
                for(int g=1;g<=s;g++)if(li[g]%2){
                    ki^=1;
                    if(ki==0)us[kt][g]=(!us[kt][g]);
                    kt=g;
                }
            }
            report(s*(s-1)/2-kk);
        }
    }
    P=p;
    if(k==3){
        for(int v=1;v<=s-2;v++){
            int kt=0,ki=0;
            for(int g=v+1;g<=s;g++)if(su(v,g)){
                ki^=1;
                if(ki==0){
                    ve<int>A;A.pb(v),A.pb(g),A.pb(kt);wk(A);
                    fli(v,g),fli(v,kt),fli(g,kt);
                }
                kt=g;
            }
        }
        return;
    }
    if(k%4==2){
        if(f%2){
            ve<int>A;
            for(int g=1;g<=k;g++)A.pb(g);
            wk(A);
            for(int g=1;g<k;g++)for(int h=g+1;h<=k;h++)us[g][h]=(!us[g][h]);
        }
    }
    if(k%2==0){
        for(int g=1;g<=s;g++)li[g]=0;
        for(int g=1;g<s;g++)for(int h=g+1;h<=s;h++)if(us[g][h])li[g]++,li[h]++;
        int kt=0,ki=0;
        for(int g=1;g<=s;g++)if(li[g]%2){
            ki^=1;
            if(ki==0)wk1(kt,g,s,k);
            kt=g;
        }
        for(int v=1;v<=s-3;v++){
            int kt=0,ki=0;
            for(int g=v+1;g<=s;g++)if(su(v,g)){
                ki^=1;
                if(ki==0){
                    int e=0;
                    if(s!=g&&s!=kt)e=s;
                    if(s-1!=g&&s-1!=kt)e=s-1;
                    if(s-2!=g&&s-2!=kt)e=s-2;
                    wk2(v,g,e,kt,s,k);
                }
                kt=g;
            }
        }
        return;
    }
    if(k%4==3){
        int kk=0;
        for(int g=1;g<=s;g++)kk+=li[g]%2;
        kk/=2;
        if(kk%2!=f%2){
            ve<int>A;
            for(int g=1;g<=k;g++)A.pb(g);
            wk(A);
            for(int g=1;g<k;g++)for(int h=g+1;h<=k;h++)us[g][h]=(!us[g][h]);
        }
    }
    for(int v=1;v<=s-3;v++){
        int kt=0,ki=0;
        for(int g=v+1;g<=s;g++)if(su(v,g)){
            ki^=1;
            if(ki==0){
                int e=0;
                if(s!=g&&s!=kt)e=s;
                if(s-1!=g&&s-1!=kt)e=s-1;
                if(s-2!=g&&s-2!=kt)e=s-2;
                wk2(v,g,e,kt,s,k);
            }
            kt=g;
        }
    }
}