#include<bits/stdc++.h>
#define For(i,j,k) for(int i=(j);i<=(k);i++)
#define ForD(i,j,k) for(int i=(j);i>=(k);i--)
#define int long long
#define endl '\n'
using namespace std;
bool Mbe;
const int N=205,inf=1e9;
int n,k;
int s[N];
namespace BF{
    int t[N];
    bool chk(int len){
        bool flg=0;
        For(l,0,len-n){
            flg=1;
            For(r,0,n-1){
                if(s[r]!=t[l+r]){
                    flg=0;
                    break;
                }
            }
            if(flg) break;
        }
        if(!flg) return 0;
        int ans=0;
        For(l,0,len-1){
            int lcp=0;
            For(r,0,min(len-1-l,n-1)){
                if(s[r]==t[l+r]) lcp++;
                else{
                    if(s[r]>t[l+r]) ans+=len-l,lcp=0;
                    break;
                }
            }
            ans+=min(n-1,lcp);
        }
        if(ans==k) return 1;
        return 0;
    }
    void solve(){
        For(len,n,15){
            For(S,0,(1<<len)-1){
                For(i,0,len-1) t[i]=S>>i&1;
                if(chk(len)){
                    For(i,0,len-1) cout<<t[i];
                    cout<<endl;
                    return;
                }
            }
        }
        cout<<"Impossible"<<endl;
    }
}
namespace B{
    void solve(){
        int cnt=n*(n+1)/2;
        cnt--;
        if(cnt>k){
            cout<<"Impossible"<<endl;
            return;
        }
        if(n==1&&k>0){
            cout<<"Impossible"<<endl;
            return;
        }
        k-=cnt;
        int num=n+k/(n-1);
        k%=(n-1);
        int oldk=k;
        pair<int,int> res={inf,0};
        {
            int ad=0;
            while(1){
                k=oldk+ad*(n-1);
                if(k>=n*(n+1)/2) break;
                if(num-ad<n) break;
                int tot=num-ad;
                while(k){
                    int len=1;
                    while(len*(len+1)/2<=k) len++;
                    len--;
                    tot+=len+1;
                    k-=(len*(len+1)/2);
                }
                res=min(res,{tot,ad});
                ad++;
            }
        }
        int ad=res.second;
        For(_,1,num-ad) cout<<0;
        k=oldk+ad*(n-1);
        while(k){
            int len=1;
            while(len*(len+1)/2<=k) len++;
            len--;
            cout<<1;
            For(_,1,len) cout<<0;
            k-=(len*(len+1)/2);
        }
        cout<<endl;
    }
}
#define pb emplace_back
namespace C{
    int lst[150][20000];
    void solve(){
        int m=n-1;
        while(1){
            m++;
            int mn=0;
            For(i,1,m) mn+=min(i,n-1);
            if(mn>k) break;
            int delta=m*(m+1)/2-k;
            if(delta<=0) continue;
            For(i,0,m){
                For(j,0,delta) lst[i][j]=0;
                lst[i][0]=-1;
            }
            For(i,n,m){
                int vl=(i-n+1)*(i-n+2)/2;
                if(vl<=delta) lst[i][vl]=i;
                else break;
            }
            For(i,0,m){
                For(j,0,delta){
                    if(lst[i][j]){
                        For(k,n,m-i-1){
                            int vl=(k-n+1)*(k-n+2)/2*(i+2);
                            if(j+vl<=delta) lst[i+k+1][j+vl]=k;
                            else break;
                        }
                    }
                }
            }
            For(i,0,m) if(lst[i][delta]){
                vector<int> ans; ans.clear();
                For(_,0,m-i) ans.pb(0);
                int x=i,y=delta;
                while(y){
                    int len=lst[i][delta];
                    int x_=x-len-1,y_=y-(len-n+1)*(len-n+2)/2*(x-len+1);
                    For(_,1,len) ans.pb(1);
                    if(x_>=0) ans.pb(0);
                    x=x_,y=y_;
                }
                reverse(ans.begin(),ans.end());
                for(int x:ans) cout<<x;
                cout<<endl;
                return;
            }
        }
        cout<<"Impossible"<<endl;
    }
}
void solve(int cid){
    cin>>n>>k;
    For(i,0,n-1){
        char x; cin>>x;
        s[i]=x-'0';
    }
    if(cid<=3) BF::solve();
    else if(cid>=4&&cid<=6) B::solve();
    else if(cid>=7&&cid<=9) C::solve();
    else cout<<"Impossible"<<endl;
}
bool Med;
signed main(){
    fprintf(stderr,"%.3lf MB\n",(&Mbe-&Med)/1048576.0);
    freopen("string.in","r",stdin), freopen("string.out","w",stdout);
    ios::sync_with_stdio(false); cin.tie(0),cout.tie(0);
    int cid,_=1;
    cin>>cid>>_;
    while(_--) solve(cid);
    cerr<<1e3*clock()/CLOCKS_PER_SEC<<" ms\n";
    return 0;
}