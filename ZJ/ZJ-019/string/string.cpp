#include <bits/stdc++.h>
#define ll long long 
#define v1 first 
#define v2 second 
#define sc scanf 
#define pr printf 
#define INF 0x3f3f3f3f3f3f3f3fll
#define IINF 0x3f3f3f3f
#define lowbit(x) ((x)&(-(x)))
using namespace std;
const int N=6e3+5;
int lst[N];
int ans[N];
int divv(int k,int lim){
    if(!k)return 0;
    if(ans[k])return ans[k];
    int l=1,r=lim;
    while(l<r){
        int mid=(l+r>>1)+1;
        if(mid*(mid-1)/2<=k)l=mid;
        else r=mid-1;
    }
    lst[k]=l;
    ans[k]=l+divv(k-l*(l-1)/2,lim);
    return ans[k];
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int _,t;
    cin>> _ >> t;
    while(t--){
        int n,k;
        cin>> n >> k;
        string s;
        int mk=k;
        cin>> s;s=' '+s;
        bool st=1;
        for(int i=1; i <= n; i++)st&=s[i]=='0';
        for(int i=1; i <= n; i++){
            for(int j=i; j <= n; j++){
                if(i==1&&j==n)continue;
                string ss=" ";
                for(int l=i; l <= j; l++)ss+=s[l];
                k-=ss<s;
            }
        }
        if(k<0){
            cout<<"Impossible\n";
            continue;
        }
        if(st){
            if(n==1){
                if(k)
                cout<<"Impossible\n";
                else cout<<"0\n";
                continue;
            }
            // cout << 514;
            int res=IINF;
            memset(ans,0,sizeof(ans));
            int pos=0;
            for(int i=0; i*(n-1) <= k; i++){
                int now=i+divv(k-i*(n-1),n);
                if(now<res)res=now,pos=i;
            }
            for(int i=1; i <= pos+n; i++)cout << '0';
            vector<int> v;
            int now=k-pos*(n-1);
            while(now){
                v.push_back(lst[now]);
                now=now-lst[now]*(lst[now]-1)/2;
            }
            for(auto y:v){
                cout << '1';
                for(int i=1; i < y; i++)cout << '0';
            }
            cout << '\n';continue;
        }
        // cerr<<114<<endl;
        bool chk=0;
        for(int len=n; len <= 15; len++){
            for(int i=0; i < 1<< len; i++){
                bool ok=0;
                for(int j=0; j+n <=len; j++){
                    bool ok2=1;
                    for(int l=j; l < j+n; l++){
                        ok2&=(int)(s[l-j+1]-'0')==(i>>l&1);
                    }
                    if(ok2){
                        ok=1;break;
                    }
                }
                if(!ok)continue;
                int cnt=0;
                for(int j=0; j < len; j++){
                    for(int l=j; l < len; l++){
                        string ss=" ";
                        for(int gg=j; gg <= l; gg++){
                            ss+=(i>>gg&1)+'0';
                        }
                        cnt+=ss<s;
                    }
                }
                if(cnt==mk){
                    for(int j=0; j < len; j++){
                        cout << (i>>j&1);
                    }
                    cout << '\n';
                    chk=1;
                    // exit(0);
                    break;
                }
            }
            if(chk)break;
        }
        if(!chk){
            cout <<"Impossible\n";
        }
    }
    return 0;
}