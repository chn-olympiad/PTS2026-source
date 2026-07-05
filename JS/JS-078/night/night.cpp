#include<bits/stdc++.h>
#define gc getchar
#define pc putchar
#define pcn putchar('\n')
#define pck putchar(' ')
#define mp make_pair
#define fir first
#define sec second
#define pb push_back
//#define int long long

using namespace std;

int read(){
    int f=1,x=0;
    char ch=gc();
    while(!isdigit(ch) && ch!='-')ch=gc();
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

void freo(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
}

deque<int> now,b;
int n,m;
int a[200200];
int op[20020];
bool ok=0;
void dfs(int dep){
    if(ok)return;
    //for(int i=0;i<now.size();i++)cout<<now[i]<<' ';
    //cout<<endl;
    if(dep>n-m){
        if(now==b){
            ok=1;
            puts("Yes");
            for(int i=1;i<=n-m;i++){
                print(op[i]);
                pck;
            }
            pcn;
        }
        return;
    }
    for(int i=1;i<=2;i++){
        int res1,res2;
        if(i==1){
            res1=now.front();
            now.pop_front();
            res2=now.front();
            now.pop_front();
            now.push_back(res1 ^ res2);
        }else{
            res1=now.back();
            now.pop_back();
            res2=now.back();
            now.pop_back();
            now.push_front(res1 ^ res2);
        }
        op[dep]=i;
        dfs(dep+1);
        if(i==1){
            now.push_front(res2);
            now.push_front(res1);
            now.pop_back();
        }else{
            now.push_back(res2);
            now.push_back(res1);
            now.pop_front();
        }
    }
}
signed main(){
    freo();
    int testcase=read(),T=read();
    while(T--){
        n=read(),m=read();
        now.clear(),b.clear();
        for(int i=1;i<=n;i++){
            int x=read();
            now.push_back(x);
        }
        for(int i=1;i<=m;i++){
            int x=read();
            b.push_back(x);
        }
        if(testcase<=2){
            ok=0;
            dfs(1);
            if(!ok)puts("No");
        }else if(m==1){
            int res=0;
            for(int i=0;i<n;i++)res=res^now[i];
            if(res==b[0]){
                puts("Yes");
                for(int i=1;i<=n-m;i++)print(1),pck;
                pcn;
            }else puts("No");
        }else puts("No");
    }
    return 0;
}

/*
AutumnQ(luogu uid=1038710)
STOSTOSTOSTOSTO LXGOD,TheSky233,czx,rym(AFOed) OrzOrzOrzOrzOrz
STOSTOSTOSTOSTO chennie,Cubber,chenmohan,absi2011,hyman00 OrzOrzOrzOrzOrz
Password:Win@2026SX_Day1#AK!
*/

