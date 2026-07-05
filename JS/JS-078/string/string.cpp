#include<bits/stdc++.h>
#define gc getchar
#define pc putchar
#define pcn putchar('\n')
#define pck putchar(' ')
#define mp make_pair
#define fir first
#define sec second
#define pb push_back
#define int long long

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
    //cout<<"print:"<<x<<endl;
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
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
}

int ans=2147483647;
int k,n;
int a[20200],b[20200];
int ans1[200200];

bool chk(int l,int r){
    for(int i=1;i<=min(r-l+1,n);i++){
        if(a[i]>b[i+l-1])return true;
        if(a[i]<b[i+l-1])return false;
    }
    if(r-l+1<n)return true;
    return false;
}
void dfs(int len){
    /*print(len),pck;
    for(int i=1;i<len;i++){
        print(b[i]);
    }
    pcn;*/
    if(len>15)return;
    if(len>=ans)return;
    int cnt=0;
    for(int i=1;i<len;i++){
        for(int j=i;j<len;j++){
            if(chk(i,j))cnt++;
            else break;
        }
    }
    //cout<<"CNT:"<<cnt<<endl;
    if(cnt>k)return;
    bool ok=0;
    for(int i=1;i<=len-n;i++){
        bool res=1;
        for(int j=1;j<=n;j++){
            if(a[j]!=b[j+i-1])res=0;
        }
        if(res){
            ok=1;
            break;
        }
    }
    //if(ok)cout<<"OK"<<endl;
    if(cnt==k && ok){
        ans=len-1;
        for(int i=1;i<len;i++)ans1[i]=b[i];
        return;
    }
    for(int i=0;i<=1;i++){
        b[len]=i;
        dfs(len+1);
    }
}

int get01(){
    char ch=gc();
    while(ch!='0' && ch!='1')ch=gc();
    return (ch^48);
}

string solve0ans="Impossible";
int lensolve0ans=2147483647;
string solve0res;
void solve0(){
    int self=n*(n+1)/2-1;
    int len=n;
    int las=0,llas=-1;
    if(len>=n)las=(len*2-n+2)*(n-1)/2;
    else las=len*(len+1)/2;
    int reslen=0;
    while(las<=k){
        //cout<<len<<' '<<las<<endl;
        llas=las;
        len++;
        if(len>=n)las=(len*2-n+2)*(n-1)/2;
        else las=len*(len+1)/2;
        len--;
        solve0res="";
        for(int i=1;i<=len;i++)solve0res+="0";
        int kk=k-llas;
        int now=len-1;
        while(kk){
            //cout<<kk<<' '<<now<<endl;
            int val=0;
            if(now>=n)val=(now*2-n+2)*(n-1)/2;
            else val=now*(now+1)/2;
            while(kk>=val){
                solve0res+="1";
                kk-=val;
                for(int i=1;i<=now;i++)solve0res+="0";
            }
            now--;
        }
        len++;
        if((int)solve0res.size()<lensolve0ans)lensolve0ans=(int)solve0res.size(),solve0ans=solve0res;
    }
}
signed main(){
    freo();
    int testcase=read(),T=read();
    while(T--){
        n=read(),k=read();
        for(int i=1;i<=n;i++){
            a[i]=get01();
        }
        if(testcase<=3){
            ans=2147483647;
            dfs(1);
            if(ans==2147483647){
                puts("Impossible");
                //exit(0);
            }else{
                //print(ans);
                //pcn;
                for(int i=1;i<=ans;i++)print(ans1[i]);
                pcn;

            }
        }else if(testcase<=6){
            //cout<<"SOLVE0";
            solve0ans="Impossible";
            lensolve0ans=2147483647;
            solve0();
            cout<<solve0ans<<endl;
        }else puts("Impossible");
    }
    return 0;
}

/*
AutumnQ(luogu uid=1038710)
STOSTOSTOSTOSTO LXGOD,TheSky233,czx,rym(AFOed) OrzOrzOrzOrzOrz
STOSTOSTOSTOSTO chennie,Cubber,chenmohan,absi2011,hyman00 OrzOrzOrzOrzOrz
Password:Win@2026SX_Day1#AK!

Noooo,I can't win.
*/
