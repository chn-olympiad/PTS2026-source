#include<bits/stdc++.h>
using namespace std;
#define int long long
int read(){
    char ch=getchar();
    int n=0,f=1;
    while(!isdigit(ch)){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        n=n*10+ch-'0';
        ch=getchar();
    }
    return n*f;
}
int c,t;
int n,m;
int a[255],b[255];
void no(){cout<<"No\n";}
void yes(){cout<<"Yes\n";}
void solve(){
    n=read(),m=read();int xa=0,xb=0;
    for(int i=1;i<=n;i++)a[i]=read(),xa^=a[i];
    for(int i=1;i<=m;i++)b[i]=read(),xb^=b[i];
    if(xa!=xb){
        no();
        return;
    }
    if(c<=2){
        for(int i=0;i<(1<<(n-m));i++){
            vector<int> op;
            for(int j=0;j<n-m;j++){
                if(i&(1<<j))op.push_back(1);
                else op.push_back(2);
            }
            deque<int> dq;
            for(int j=1;j<=n;j++)dq.push_back(a[j]);
            for(auto v:op){
                if(v==1){
                    int x=dq.front();dq.pop_front();
                    int y=dq.front();dq.pop_front();
                    dq.push_back((x^y));
                }
                else{
                    int x=dq.back();dq.pop_back();
                    int y=dq.back();dq.pop_back();
                    dq.push_front((x^y));
                }
            }
            vector<int> vc;
            for(int j=0;j<m;j++)vc.push_back(dq.front()),dq.pop_front();
            bool o=1;
            for(int j=0;j<m;j++)o&=vc[j]==b[j+1];
            if(o){
                yes();
                for(auto v:op)cout<<v<<' ';
                cout<<"\n";
                return;
            }
        }
        no();
        return;
    }
    if(c==3){
        int xo=0;
        for(int i=1;i<=n;i++)xo^=a[i];
        if(xo!=b[1])no();
        else{
            yes();
            for(int i=1;i<=n-m;i++)cout<<1<<' ';
            cout<<"\n";
        }
        return;
    }
    if(c<=6){
        int xo=0;
        for(int i=1;i<=n;i++)xo^=a[i];
        for(int i=1;i<=n;i++)a[i]^=a[i-1];
        for(int l=1;l<=n;l++){
            for(int r=l;r<=n;r++){
                if(r%3==(3-n%3)%3&&l%3!=(4-n%3)%3){
                    if((a[r]^a[l-1])==b[1]){
                        yes();
                        for(int i=1;i<=n-m;i++)cout<<1<<" ";
                        cout<<"\n";
                        return;
                    }
                }
                if(l%3==(4-n%3)%3&&r%3!=(3-n%3)%3){
                    if((xo^(a[r]^a[l-1]))==b[1]){
                        yes();for(int i=1;i<=n-m;i++)cout<<1<<" ";
                        cout<<"\n";
                        return;
                    }
                }
            }
        }
        no();
        return;
    }
    if(c<=11){
        if((n-m)%3){
            no();
            return;
        }
        if(n==m){
            bool o=1;
            for(int i=1;i<=n;i++)o&=(a[i]==b[i]);
            if(!o)no();
            else{
                yes();
                cout<<"\n";
            }
            return;
        }
        vector<int> seq;vector<int> ans;
        for(int i=1;i<=n;i++)seq.push_back(a[i]);
        for(int i=1;i<=m;i++)ans.push_back(b[i]);
        int x1=seq.back();seq.pop_back();
        int x2=seq.back();seq.pop_back();
        int x3=seq.back();seq.pop_back();
        int x4=seq.back();seq.pop_back();
        seq.push_back((x1^x2^x3^x4));
        for(int i=3,j=3;j<(int)ans.size()&&i<(int)seq.size();j++){
            int now=seq[i];bool f=0;
            for(int k=i;k<(int)seq.size();k+=3){
                if(k!=i){
                    now^=seq[k];now^=seq[k-1];now^=seq[k-2];
                    
                }if(now==ans[j]){
                        i=k+1;f=1;
                        break;
                    }
            }
            if(!f){
                no();return;
            }
        }
        yes();
        for(int i=1;i<=n-m;i++)cout<<1<<" ";
        cout<<"\n";
        return;
    }
}
signed main(){
    freopen("night.in","r",stdin);
   freopen("night.out","w",stdout);
    c=read(),t=read();
    while(t--)solve();
    return 0;
}
/*
g++ -std=c++14 -O2 -fsanitize=address,undefined -Wall -Wextra night.cpp -o night
*/