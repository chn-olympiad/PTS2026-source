#include<bits/stdc++.h>
#define For(i,j,k) for(int i=(j);i<=(k);i++)
#define ForD(i,j,k) for(int i=(j);i>=(k);i--)
#define int long long
#define endl '\n'
using namespace std;
bool Mbe;
const int N=255;
int n,m;
int a[N],b[N];
namespace BF{
    static int arr[N*3];
    void solve(){
        int len=n-m;
        For(S,0,(1<<len)-1){
            For(i,n+1,(n<<1)) arr[i]=a[i-n];
            int l=n+1,r=n<<1;
            For(i,0,len-1){
                if(S>>i&1){
                    arr[l-1]=arr[r]^arr[r-1];
                    l--,r-=2;
                }else{
                    arr[r+1]=arr[l]^arr[l+1];
                    l+=2,r++;
                }
            }
            bool flg=1;
            For(i,l,r) if(arr[i]!=b[i-l+1]){
                flg=0;
                break;
            }
            if(flg){
                cout<<"Yes"<<endl;
                For(i,0,len-1) cout<<(S>>i&1)+1<<(i==len-1?'\n':' ');
                return;
            }
        }
        cout<<"No"<<endl;
    }
}
namespace T{
    int sum[N];
    void solve(){
        For(i,1,n) sum[i]=sum[i-1]^a[i];
        For(p0,1,n) For(p1,p0,n){
            if((p1-p0+1)%3==1){
                int x=(p0-1)%3,y=(n-p1)%3;
                if(x==y) continue;
                if(x==(y+1)%3){
                    if((sum[p1]^sum[p0-1])==b[2]){
                        int nw;
                        cout<<"Yes"<<endl;
                        nw=p0-1;
                        while(nw>=4){
                            cout<<1<<' '<<1<<' '<<2<<' ';
                            nw-=3;
                        }
                        nw=n-p1;
                        while(nw>=4){
                            cout<<2<<' '<<2<<' '<<1<<' ';
                            nw-=3;
                        }
                        while(x>=2||y>=2){
                            if(x>=2){
                                cout<<1<<' ';
                                x-=2,y++;
                            }else{
                                cout<<2<<' ';
                                y-=2,x++;
                            }
                        }
                        nw=p1-p0+1;
                        while(nw>=4){
                            cout<<2<<' '<<2<<' '<<1<<' ';
                            nw-=3;
                        }
                        cout<<endl;
                        return;
                    }
                }else{
                    if((sum[p1]^sum[p0-1])==b[1]){
                        int nw;
                        cout<<"Yes"<<endl;
                        nw=p0-1;
                        while(nw>=4){
                            cout<<1<<' '<<1<<' '<<2<<' ';
                            nw-=3;
                        }
                        nw=n-p1;
                        while(nw>=4){
                            cout<<2<<' '<<2<<' '<<1<<' ';
                            nw-=3;
                        }
                        while(x>=2||y>=2){
                            if(x>=2){
                                cout<<1<<' ';
                                x-=2,y++;
                            }else{
                                cout<<2<<' ';
                                y-=2,x++;
                            }
                        }
                        nw=p1-p0+1;
                        while(nw>=4){
                            cout<<1<<' '<<1<<' '<<2<<' ';
                            nw-=3;
                        }
                        cout<<endl;
                        return;
                    }
                }
            }
        }
        cout<<"No"<<endl;
        return;
    }
}
#define pb emplace_back
namespace B{
    bool chk(int p){
        int pos=p;
        vector<pair<int,int>> res;
        res.clear();
        For(i,p,m){
            int lft=pos,rgt=pos,val=a[pos];
            bool flg=0;
            while(rgt<n){
                ++rgt;
                val^=a[rgt];
                if((rgt-lft+1)%3==1&&val==b[i]){
                    flg=1;
                    res.pb(lft,rgt);
                    break;
                }
            }
            if(!flg) return 0;
            pos=rgt+1;
        }
        res.back().second=n;
        if((res.back().second-res.back().first+1)%3!=1) return 0;
        cout<<"Yes"<<endl;
        reverse(res.begin(),res.end());
        for(auto [l,r]:res){
            int nw=r-l+1;
            while(nw>4){
                cout<<2<<' '<<2<<' '<<1<<' ';
                nw-=3;
            }
            cout<<2<<' '<<2<<' ';
        }
        For(_,1,(int)res.size()) cout<<1<<' ';
        cout<<endl;
        return 1;
    }
    void solve(){
        For(i,4,m){
            if(chk(i)) return;
            if(a[i]!=b[i]) break;
        }
        cout<<"No"<<endl;
    }
}
void solve(int cid){
    cin>>n>>m;
    int suma=0,sumb=0;
    For(i,1,n) cin>>a[i],suma^=a[i];
    For(i,1,m) cin>>b[i],sumb^=b[i];
    if(suma!=sumb){
        cout<<"No"<<endl;
        return;
    }
    if(m==1){
        int ans=0;
        For(i,1,n) ans^=a[i];
        if(ans==b[1]){
            cout<<"Yes"<<endl;
            For(_,1,n-m) cout<<1<<(_==n-m?'\n':' ');
            cout<<endl;
        }else cout<<"No"<<endl;
        return;
    }
    if(cid<=2){
        BF::solve();
    }else if(cid>=4&&cid<=6){
        T::solve();
    }else if(cid>=7&&cid<=11){
        B::solve();
    }else cout<<"No"<<endl;
}
bool Med;
signed main(){
    fprintf(stderr,"%.3lf MB\n",(&Mbe-&Med)/1048576.0);
    freopen("night.in","r",stdin), freopen("night.out","w",stdout);
    ios::sync_with_stdio(false); cin.tie(0),cout.tie(0);
    int cid,_=1;
    cin>>cid>>_;
    while(_--) solve(cid);
    cerr<<1e3*clock()/CLOCKS_PER_SEC<<" ms\n";
    return 0;
}
/*
11 1
50 5
1 1 1 153679050 389491256 614762126 330646372 1069961504 145615012 284563638 537707342 38514896 107974554 934701792 450187312 188086376 299817464 1068186386 566779234 1026026190 480258186 802551444 937773636 213834788 449377204 330834010 27558012 614488584 996557804 870689654 234553156 363551418 591437136 401676814 461486792 889464658 399797568 726015708 358002328 1061981638 433799254 379250486 959962772 712979366 112572864 422918006 660589512 728724470 372607314 205507758
1 1 1 55589662 278959470
*/