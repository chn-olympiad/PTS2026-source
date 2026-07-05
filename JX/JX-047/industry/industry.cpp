#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=4e3+10;
typedef long long ll;
ll c,k;
ll idx,ne[N*2],f[N*2],cnt[N*2];
void add(int x,int y){
    f[++idx]=ne[x];
    ne[x]=idx;
    cnt[idx]=y;
    return;
}
ll ox,oy,s,t,r;
inline ll read(){
    ll f=1,x=0;
    char ch;
    ch=getchar();
    while(ch<'0' || ch>'9'){
    if(ch=='-') f=-1;
    ch=getchar();
    }
    while(ch>='0' && ch<='9'){
        x=10*x+(ch-'0');
        ch=getchar();
    }
    return x*f;
}
inline void write(int x){
    if(x<0){
        putchar('-');
        x=-x;
    }
    if(x==0){
        putchar('0');
        return;
    }
    ll y[10000],ly=0;
    while(x){
        ly++;
        y[ly]=x%10;
        x/=10;
    }
    for(int i=ly;i>=1;i--){
        char ch=y[i]+'0';
        putchar(ch);
    }
}
int rr,h,o;
typedef pair<int,int> PII;
priority_queue<PII> p,q;
int v[M][M];
int xx(int fj,int dq){
    int dd=0;
    //cout<<dq<<endl;
    for(int i=ne[dq];i;i=f[i]){
        int y=cnt[i];
       //cout<<y<<endl;
        if(y==fj) continue;
        int yy=xx(dq,y);
        if(yy==0) dd+=1;
        else dd+=yy*2;
    }
    //if(dd==0) dd=1;
    if(dd>o) rr++;
    //if(dd==0) dd=1;
    return dd;
}
int find0(int fj,int g,int xz){
    //cout<<g<<endl;
    if(g==xz){
          //  cout<<1<<endl;
        return xx(fj,g);
    }
    int dd=-1;
    for(int i=ne[g];i;i=f[i]){
        int y=cnt[i];
  //  cout<<y<<endl;
        if(y==fj) continue;
        dd=max(find0(g,y,xz),dd);
    }
    return dd;
}
int find1(ll g,ll xz){
    rr=0;
    h=xz;
    //jl(-1,g);
    o=find0(-1,g,xz);
    //cout<<o<<" "<<31<<endl;
    rr=0;
    xx(-1,g);
    //cout<<rr<<endl;
    if(rr>=r) return 0;
    else return 1;
}
int find2(int fj,int dq,int mb,int deep){
    if(dq==mb) {
            //cout<<deep<<endl;
        return deep;
    }
    int dd=-1;
    for(int i=ne[dq];i;i=f[i]){
        int y=cnt[i];
    if(y==fj) continue;
    dd=max(dd,find2(dq,y,mb,deep+1));
    }
    return dd;
}
int qq[N],l;
int find3(int fj,int dq,int xz){
    if(dq==xz){
        qq[++l]=xz;
        return 1;
    }
    int dd=0;
    for(int i=ne[dq];i;i=f[i]){
        int y=cnt[i];
        if(y==fj) continue;
        int yy=find3(dq,y,xz);
        if(yy){
            dd++;
            qq[++l]=dq;
        }

    }
    return dd;
}
int find4(int s,int t){
    find3(-1,s,t);
    ll dd=0;
    if(ox==oy && ox==1){
        for(int i=1;i<=l;i++){
            for(int j=1;j<=l;j++){
                dd+=find1(qq[i],qq[j]);
            }
        }
    }
    else if(ox==1){
        for(int i=1;i<=l;i++){
            dd+=find1(qq[i],t);
        }
    }
    else{
        for(int i=1;i<=l;i++){
            dd+=find1(s,qq[i]);
        }
    }
    return dd;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read();
    k=read();
    for(int i=1;i<k;i++){
    ll x,y;
    x=read();
    y=read();
    add(x,y);
    add(y,x);
    }
    ll m;
    m=read();
    //cout<<m<<endl;
    while(m--){
        s=read();
        t=read();
        ox=read();
        oy=read();
        r=read();
        if(r==1){
            if(ox && oy) write(find2(-1,s,t,1));
            else if(ox==1 || oy==1) write(1);
            else if(s==t) write(1);
            else write(0);
            cout<<endl;
        }
        else if(ox==0 && oy==0){
                //cout<<1<<endl;
            write(find1(s,t));
            cout<<endl;
        }
        else{
            write(find4(s,t));
            cout<<endl;
        }
    }
    return 0;
}
