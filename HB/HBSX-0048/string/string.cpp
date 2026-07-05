#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
template<typename T>
void read(T &x){
    x=0;
    char c=getchar();bool f=0;
    while(c>'9'||c<'0'){if(c=='-'){f=1;}c=getchar();}
    while(c<='9'&&c>='0'){x=(x<<3)+(x<<1)+c-48;c=getchar();}
    if(f){x=-x;}return ;
}
const int N = 1e3+10;
const int S = (1<<15);
#define pb push_back
string s;
int n,k;
bool f=0;
bool check(int len){
    string t,q;t.clear();
    q.clear();
    int ans=0;bool t1=0;
    for(int i=0;i<(1<<len);i++){
        int ti=i;
        // cout<<"I"<<i<<" "<<len<<endl;
        q.clear();ans=0;
        for(int j=len;j>=1;j--){
            if(i&1){q.pb('1');}
            else {q.pb('0');}
            i>>=1;
        }
        i=ti;
        t1=0;
        for(int j=1;j<=len-n+1;j++){
            t.clear();
            for(int k=1;k<=n;k++){
                t.pb(q[j+k-2]);
            }
            if(t==s){t1=1;break;}
        }
        if(!t1){continue;}
        for(int j=1;j<=len;j++){
            t.clear();
            for(int k=j;k<=len;k++){
                t.pb(q[k-1]);
                if(t<s){ans++;}
            }
        }
        if(ans==k){
            cout<<q<<endl;
            f=1;
            return true;
        }
    }
    return false;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    // freopen("input.txt","r",stdin);
    int c,t;
    read(c);read(t);
    while(t--){
        f=0;
        read(n);read(k);
        cin>>s;
        for(int j=n;j<=15;j++){
            // cout<<"J"<<j<<endl;
            if(check(j)){break;}
        }
        if(!f){puts("Impossible");}
        // cout<<"ED"<<endl;
    }
    return 0;
}