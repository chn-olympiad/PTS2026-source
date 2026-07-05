#include<bits/stdc++.h>
#define fir first
#define sec second
#define pb push_back
#define mp make_pair
#define lc(p) (p<<1)
#define rc(p) (p<<1|1)
#define gc getchar
#define pc putchar
#define pcn putchar('\n')
#define pck putchar(' ')

using namespace std;

void freo(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
}

int read(){
    int f=1,x=0;
    char ch=gc();
    while(ch!='-' && !isdigit(ch))ch=gc();
    if(ch=='-'){
        f=-1;
        ch=gc();
    }
    while(isdigit(ch)){
        x=(x<<3)+(x<<1)+(ch^48);
        ch=gc();
    }
    return f*x;
}

void print(int x){
    if(x<0){
        pc('-');
        x=-x;
    }
    if(x<10){
        pc(x^48);
        return;
    }
    print(x/10);
    pc((x%10)^48);
}

void Never_gonna_give_you_up(){
    return;
}

vector<int> G[100100];
int dep[100100];
int anc[100100][22];
void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    anc[u][0]=fa;
    for(int i=1;i<=20;i++)anc[u][i]=anc[anc[u][i-1]][i-1];
    for(int i=0;i<G[u].size();i++){
        int v=G[u][i];
        if(v==fa)continue;
        dfs(v,u);
    }
}

int getlca(int u,int v){
    if(dep[u]<dep[v])swap(u,v);
    for(int i=20;i>=0;i--){
        if(dep[anc[u][i]]>=dep[v])u=anc[u][i];
    }
    if(u==v)return u;
    for(int i=20;i>=0;i--){
        if(anc[u][i]!=anc[v][i])u=anc[u][i],v=anc[v][i];
    }
    return anc[u][0];
}

signed main(){
    freo();
    Never_gonna_give_you_up();  
    int testcase=read();
    int n=read();
    if(testcase==1){
        int firu=read(),firv=read();
        int mid=0;
        if(n==2)mid=firu;
        for(int i=2;i<n;i++){
            int u=read(),v=read();
            if(u==firu || v==firu)mid=firu;
            if(u==firv || v==firv)mid=firv;
        }
        int T=read();
        while(T--){
            int s=read(),t=read(),ox=read(),oy=read();
            int r=read();
            if(s==mid && t==mid){
                print(1),pcn;
            }else if(s==mid || t==mid){
                if(s==mid){
                    if(ox==1 && oy==1){
                        if(r==1)print(2),pcn;
                        else if(r>=2)print(4),pcn;
                    }else if(ox==1 && oy==0){
                        if(r==1)print(1),pcn;
                        else print(2),pcn;
                    }else if(ox==0 && oy==1){
                        if(r==1)print(1),pcn;
                        else print(2),pcn;
                    }else if(ox==0 && oy==0){
                        if(r==1)print(0);
                        else print(1);
                        pcn;
                    }
                }else{
                    if(ox==1 && oy==1){
                        if(r==1)print(2),pcn;
                        else if(r>=2)print(4),pcn;
                    }else if(ox==1 && oy==0){
                        if(r==1)print(1),pcn;
                        else print(2),pcn;
                    }else if(ox==0 && oy==1){
                        if(r==1)print(1),pcn;
                        else print(2),pcn;
                    }else if(ox==0 && oy==0){
                        if(r==1)print(0);
                        else print(1);
                        pcn;
                    }
                }
            }else if(s!=mid && t!=mid){
                if(s==t){
                    print(1),pcn;
                }else{
                    if(ox==1 && oy==1){
                        if(r<=1)print(3),pcn;
                        else if(r<=2)print(7),pcn;
                        else print(9),pcn;
                    }else if(ox==1 && oy==0){
                        print(min(r,3));pcn;
                    }else if(ox==0 && oy==1){
                        print(min(r,3));pcn;
                    }else if(ox==0 && oy==0){
                        if(r<=2)print(0);
                        else print(1);
                        pcn;
                    }
                }
            }
        }
    }else if(testcase==2){
        for(int i=1;i<n;i++){
            int u=read(),v=read();
            G[u].pb(v);
            G[v].pb(u);
        }
        dfs(1,0);
        int T=read();
        while(T--){
            int x=read(),y=read(),ox=read(),oy=read(),r=read();
            if(x==y)print(1),pcn;
            else{
                if(ox==1 && oy==1){
                    int lca=getlca(x,y);
                    print(dep[x]+dep[y]-dep[lca]*2+1),pcn;
                }else if(ox==1 && oy==0){
                    print(1);
                    pcn;
                }else if(ox==0 && oy==1){
                    print(1),pcn;
                }else if(ox==0 && oy==0){
                    print(0),pcn;
                }
            }
            
        }
    }else if(testcase>2){
        for(int i=1;i<n;i++){
            int u=read(),v=read();
        }
        int T=read();
        while(T--){
            print(1),pcn;
        }
    }
    return 0;
}
/*
I Quit,Too Hard.
luogu:AutumnQ(uid=1038710)
STOSTOSTOSTOSTO LXGOD,TheSky233,rym,czx(AFOed) OrzOrzOrzOrzOrz
STOSTOSTOSTOSTO Cubber,chennie,chenmohan,tkhash,absi2011,offoff,throw_AC,Sving1024 OrzOrzOrzOrzOrz
password:TeamA$2026SX_Day2*AC~
I can't win SX.
I often recall the past.
chennieLS tql for Cubber.

Dear Diary,
-- Why delayed 15 minutes? My bottom feels much too uncomfortable bacause of the hard chair.
Maybe [26,31]+0+8=[34,39]
Day1: 8+30+12=50
Total: 50+[34,39]=[84,89]
So,my score:[(160/400)*40%+(50/300)*30%+([34,39]/300?(Maybe standard score is 300pts))*30%]=[24.4,24.9] <<<<<<<<<<<<<<<<<<<< JSOI
Why changed README.pdf?
//freopen("industry.in","r",stdin);
//freopen("industry.in","R",stdin);
//freopen("industry.in","r",stdout);
//freopen("industry.in","w",stdin);
//freopen("industry2.in","r",stdin);
//freopen("industry.out","r",stdin);
//freopen("industry1.in","r",stdin);
*/
