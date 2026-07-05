#include<bits/stdc++.h>
using namespace std;
int n,k,ans,le,sh;
string s;
int qlr(int r,int m){return((1<<m)-1)&(ans>>r);}
int qai(int x){return qlr(x,1);}
bool cmp(int l,int r){
    int d=l-r+1,h=qlr(r,d),hs=sh;
    if(d>n)hs<<=(d-n);
    if(d<n){h<<=(n-d);if(h==sh)return 1;}
    return h<hs;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,t;cin>>c>>t;while(t--){
        cin>>n>>k>>s;
        if(n<=15){
            bool fd=0;sh=0;
            for(int i=0;i<s.size();i++)sh=(sh<<1)+(s[i]-'0');
            for(le=n;le<16;le++){
                for(ans=0;ans<(1<<le);ans++){
                    bool bh=0;int ct=0;
                    for(int i=0;i<=le-n&&!bh;i++)bh=(sh==qlr(i,n));
                    if(!bh)continue;
                    for(int i=0;i<le;i++)
                        for(int j=i;j>=0;j--){
                            if(cmp(i,j))ct++;
                            else break;
                        }
                    if(ct==k){fd=1;break;}
                }
                if(fd)break;
            }
            if(fd){
                for(int i=le-1;i>=0;i--)cout<<qai(i);
            }else cout<<"Impossible";
        }else if(c>3&&c<7){
            le=k+(n-1)*(n-2)/2;
            if(n==1||le%(n-1))cout<<"Impossible";
            else{le/=n-1;for(int i=0;i<le;i++)cout<<0;}
        }else if(c>6&&c<=9){
            for(le=1;le<n;le++){
                k-=le;
                if(k<=0){
                    if(k<0)cout<<"Impossible";
                    else for(int i=0;i<le;i++)cout<<0;
                    break;
                }
            }
            if(k>0){
                ;//?
            }
        }
        cout<<"\n";
    }
    return 0;
}
