//GZ-024 贵州省织金育才学校 宋载航 
#include<bits/stdc++.h>
#include<chrono>
using namespace std;
using ll=long long;
using db=double;
//mt19937 rd(chrono::system_clock::now().time_since_epoch().count());
char *p1,*p2,buf[1<<20];
#define nc() (p1==p2 && (p2=(p1=buf)+fread(buf,1,100000,stdin),p1==p2)?EOF:*p1++)
inline void read(ll &x){
    x=0;
    ll f=1;
    char c=nc();
    while(c<48||c>57){
        if(c=='-') f=-1;
        c=nc();
    }
    while(c>=48&&c<=57){
        x=(x<<3)+(x<<1)+(c^48);
        c=nc();
    }
    x*=f;
}
inline void write(ll x){
    if(x<0) x=-x,putchar('-');
    if(x>9) write(x/10);
    putchar(x%10^48);
}
const ll N=209,K=3009,INF=0x3f3f3f3f3f3f3f3f;
ll c,t;
ll n,k,ans,g[N];
string str,f[N];
bitset<N> s,man,an;
void BF(ll x){
    if(x>n){
        ll l=x-1,cnt=0;
        bool gl=0;
        for(int i=1;i<=l;i++){
            if(i<=l-n+1){
                bool fl=0;
                for(int j=1;j<=n;j++){
                    if(s[j]!=man[i+j-1]){
                        fl=1;
                        break;
                    }
                }
                if(!fl){
                    gl=1;
                }
            }
            ll fl=0;
            for(int j=i;j<=l;j++){
                if(man[j]>s[j-i+1]){
                    fl=1;
                    break;
                }
                else if(man[j]<s[j-i+1]){
                    fl=2;
                    cnt+=(l-j+1);
                    break;
                }
                if((!fl)&&(j-i+1)<n) cnt++;
            }
        }
        if(gl&&cnt==k){
            if(l<ans){
                ans=l;
                an=man;
            }
        }
    }
    if(x>=16||x>=ans){
        return ;
    }
    man[x]=1;
    BF(x+1);
    man[x]=0;
    BF(x+1);
}
inline void solve(){
    ans=INF;
    s.reset(),man.reset(),an.reset();
    cin>>n>>k;
    cin>>str;
    for(int i=1;i<=n;i++){
        s[i]=str[i-1]-'0';
    }
    if(c>=0&&c<=3){
//    	cout<<ans<<"\n"; 
        BF(1);
//       	cout<<ans<<"\n"; 
        if(ans>=INF){
        	cout<<"Impossible\n";
		}
		else{
			for(int i=1;i<=ans;i++){
          		cout<<an[i];
        	}
       		cout<<"\n";
		}
    }
    if(c>=4&&c<=6){
        if(n==1||k<(((1+n)*n)/2-1)){
        	cout<<"Impossible\n";
		}
		else{
			ll del=k-(((1+n)*n)/2-1),cnt=n-1;
			for(int i=1;i<=2*(n-1);i++){
				g[i]=INF;
			}
			f[1]="0";
			g[1]=1;
			f[0]="";
			g[0]=0;
			for(int i=2;i<=2*(n-1);i++){
				for(int j=1;j<i;j++){
					if(g[j]+g[i-j]+1<g[i]){
						f[i]=f[j]+"1";
						f[i]=f[i]+f[i-j];
						g[i]=g[j]+g[i-j]+1;
					}
				}
				string ne;
				ll ls=i;
				for(int j=1;j<=i&&ls>0;j++){
					ls-=j;
					ne=ne+"0";
				}
				if(ls==0&&ne.size()<=n-1){
					f[i]=ne;
					g[i]=ne.size();
				}
			}
			cout<<str;
			while(del){
				if(del<2*cnt){
					if(del>=cnt){
						if(1+g[del-cnt]<=g[del]){
							cout<<"0";
							if(del-cnt>0){
								cout<<"1"<<f[del-cnt];
							}
							del=0;
						}
						else{
							cout<<"1"<<f[del];
							del=0;
						}
					}
					else{
						cout<<"1"<<f[del];
						del=0;
					}
				}
				else{
					cout<<"0";
					del-=cnt;
				}
			}
			cout<<"\n";
		}
    }
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--) solve();
    return 0;
}
/*
0 1
3 9
101
*/
