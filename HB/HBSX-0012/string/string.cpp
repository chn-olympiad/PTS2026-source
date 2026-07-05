#include<bits/stdc++.h>
using namespace std;
//#define int long long
typedef long long ll;
const int N=1e5+10;
int read(){
    char c=getchar();
    int num=0,flag=1;
    while(c<'0'||c>'9'){
        if(c=='-')flag=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        num=(num<<1)+(num<<3)+(c^48);
        c=getchar();
    }
    return flag*num;
}
int c,T,n,k;
string ms;
char a[20];
bool check(int len){
    bool flag=false;
    for(int l=0,r=n-1;r<len;l++,r++){
        bool ok=true;
        for(int i=l;i<=r;i++){
            if(ms[i-l]!=a[i])ok=false;
        }
        flag=flag|ok;
    }
    if(!flag)return false;
    int cnt=0;
    for(int l=0;l<len;l++){
        for(int r=l;r<len;r++){
            string now="";
            for(int i=l;i<=r;i++)now=now+a[i];
            if(now<ms)cnt++;
        }
    }
    if(cnt==k)return true;
    return false;
}
string work(){
    string ans="";
     for(int i=n;i<=15;i++){
        for(int j=0;j<(1<<i);j++){
            for(int t=0;t<i;t++){
                if((j>>(t))&1)a[t]='1';
                else a[t]='0';
            }
            if(check(i)){
                for(int t=0;t<i;t++)ans=ans+a[t];
                return ans;
            }
        }
     }
     return "Impossible";
}
void baoli(){
    while(T--){
        n=read();k=read();
        cin>>ms;
        cout<<work()<<'\n';
    }
}
void spe(){
    while(T--){
        n=read();k=read();
        int base=k;
        cin>>ms;
        int tot=0;
        for(int i=1;i<n;i++)tot+=n-i+1;
        if(tot>k||n==1)cout<<"Impossible\n";
        else{
            int tot1=0,tot2=0;
            bool flag=0;
            while(k){
                int fir=0;
                for(int i=1;i<=2050;i++){
                    int up=min(n-1,i);
                    tot=up*(i+1)-(up+1)*up/2;
                    if(tot<=k)fir=i;
                    else break;
                }
                int up=min(n-1,fir);
                tot=up*(fir+1)-(up+1)*up/2;
                k-=tot;
                if(!flag){
//                    for(int i=1;i<=fir;i++)cout<<"0";
                    flag=true;
                    tot1+=fir;
                }
                else{
//                    cout<<"1";
//                    for(int i=1;i<=fir;i++)cout<<"0";
                    tot1+=fir+1;
                }
            }
            k=base;
            flag=0;
            while(k){
                int fir=0;
                for(int i=1;i<=2050;i++){
                    int up=min(n-1,i);
                    tot=up*(i+1)-(up+1)*up/2;
                    if(tot<=k)fir=i;
                    else break;
                }
                if(!flag)fir--;
                int up=min(n-1,fir);
                tot=up*(fir+1)-(up+1)*up/2;
                k-=tot;
                if(!flag){
//                    for(int i=1;i<=fir;i++)cout<<"0";
                    flag=true;
                    tot2+=fir;
                }
                else{
//                    cout<<"1";
//                    for(int i=1;i<=fir;i++)cout<<"0";
                    tot2+=fir+1;
                }
            }
            k=base;flag=0;
            if(tot1<tot2){
                while(k){
                    int fir=0;
                    for(int i=1;i<=2050;i++){
                        int up=min(n-1,i);
                        tot=up*(i+1)-(up+1)*up/2;
                        if(tot<=k)fir=i;
                        else break;
                    }
                    int up=min(n-1,fir);
                    tot=up*(fir+1)-(up+1)*up/2;
                    k-=tot;
                    if(!flag){
                        for(int i=1;i<=fir;i++)cout<<"0";
                        flag=true;
                    }
                    else{
                        cout<<"1";
                        for(int i=1;i<=fir;i++)cout<<"0";
                    }
                }
            }
            else{
                while(k){
                    int fir=0;
                    for(int i=1;i<=2050;i++){
                        int up=min(n-1,i);
                        tot=up*(i+1)-(up+1)*up/2;
                        if(tot<=k)fir=i;
                        else break;
                    }
                    if(!flag)fir--;
                    int up=min(n-1,fir);
                    tot=up*(fir+1)-(up+1)*up/2;
                    k-=tot;
                    if(!flag){
                        for(int i=1;i<=fir;i++)cout<<"0";
                        flag=true;
                    }
                    else{
                        cout<<"1";
                        for(int i=1;i<=fir;i++)cout<<"0";
                    }
                }
            }
            cout<<"\n";
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    if(c>=1&&c<=3){
        baoli();
        return 0;
    }
    if(c>=4&&c<=6){
        spe();
        return 0;
    }
    return 0;
}
