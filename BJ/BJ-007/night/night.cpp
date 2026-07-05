#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define mkp make_pair
#define pub push_back
#define all(x) x.begin(),x.end()
#define Cl(x) memset(x,0,sizeof(x))
const int DC=1;
const ll mod=998244353;
const int N=0;
void NO(){cout<<"No\n";}
void YES(){cout<<"Yes\n";}

int cid;
int n,m;
int a[505],b[255],s[505],ss[505],leq[505],req[505];
bool dp[255][255][255][2][2];
int from[255][255][255][2][2];
int lp[255][255][2][2];
// f[l][r][k][tp1][q]
// a[l~r] -> (tp1=0?b[1~k]:b[k~m]) with mod3=q+1 and >1
// 1 means 
unordered_map<int,int>prv[255],nxt[255];
void prt(int l,int r,int k,int d,int q,int rend=-114514){
	vector<int>lens;
	if(rend!=-114514)lens.push_back(abs(rend-r));
	int pl=2,pr=1;
	if(l<=r){
		while(r>l){
			int p=from[l][r][k][d][q];
			lens.push_back(r-p);
			r=p;k--;
		}
	}else{
		swap(pl,pr);
		while(r<l){
			int p=from[l][r][k][d][q];
			lens.push_back(p-r);
			r=p;k--;
		}
	}
	reverse(all(lens));
	if(q){
		for(auto i:lens){
			int cl=0,cr=i;
			while(cl>1||cr>0){
				if(cl>1)cout<<pl<<" ",cl-=2,cr++;
				else cout<<pr<<" ",cr-=2,cl++;
			}
		}
	}else{
		for(auto&i:lens){
			int cl=0,cr=i;
			while(cr>0){
				if(cr==1)cout<<pl<<" ",cl-=2,cr++;
				else cout<<pr<<" ",cr-=2,cl++;
			}
			i=cl;
		}
		reverse(all(lens));
		for(auto i:lens){
			int cl=i,cr=0;
			while(cr>1||cl>0){
				if(cr>1)cout<<pr<<" ",cr-=2,cl++;
				else cout<<pl<<" ",cl-=2,cr++;
			}
		}
	}
}
void go(int cl,int cr,int dir){
	int pl=2,pr=1;
	if(dir==0){
		while(cr>0){
			if(cr==1)cout<<pl<<" ",cl-=2,cr++;
			else cout<<pr<<" ",cr-=2,cl++;
		}
	}else if(dir==1){
		while(cl>0){
			if(cl==1)cout<<pr<<" ",cr-=2,cl++;
			else cout<<pl<<" ",cl-=2,cr++;
		}
	}else{
		while(cr>0){
			if(cr==1)cout<<pl<<" ",cl-=2,cr++;
			else cout<<pr<<" ",cr-=2,cl++;
		}
		while(cr>1||cl>0){
			if(cr>1)cout<<pr<<" ",cr-=2,cl++;
			else cout<<pl<<" ",cl-=2,cr++;
		}
	}
}

void __INIT__(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
void __SOLVE__(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i],a[n+i]=a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	s[0]=0;
	for(int i=1;i<=n+n;i++)s[i]=s[i-1]^a[i];
	ss[n+n+1]=0;
	for(int i=n+n;i>=1;i--)ss[i]=ss[i+1]^a[i];
	if(m==1){
		if(b[1]!=s[n])return NO();
		YES();
		for(int i=1;i<n;i++)cout<<"1 ";
		cout<<"\n";
		return;
	}
	if(n-m<=16){
		int p=n-m,L=1<<p;
		for(int s=0;s<L;s++){
			deque<int>q;
			for(int i=1;i<=n;i++)q.push_back(a[i]);
			for(int i=0;i<p;i++)if(s>>i&1){
				int x,y;
				x=q.front();q.pop_front();
				y=q.front();q.pop_front();
				q.push_back(x^y);
			}else{
				int x,y;
				x=q.back();q.pop_back();
				y=q.back();q.pop_back();
				q.push_front(x^y);
			}
			bool eq=1;
			for(int i=1;i<=m;i++)eq&=q.front()==b[i],q.pop_front();
			if(eq){
				YES();
				for(int i=0;i<p;i++)if(s>>i&1)cout<<"1 ";else cout<<"2 ";
				cout<<"\n";
				return;
			}
		}
		NO();
		return;
	}
	if(m==2){
		int p=n-m;
		auto can=[&](int l,int r,int q){return r-l+1>1&&(r-l+1)%3==q;};
		for(int l=1;l<=n+1;l++)for(int r=n;r<n+l;r++)for(int st=r-n+1;st<l;st++){
			int x=n-l+1,y=r-n;
			if(!x&&!y)continue;
			// go left
			int cl=x/2+y-(x%2);
			if(cl%3){
				if(cl==1){
					if(can(st,l-1,1)&&can(r-n+1,st-1,0)){
						YES();
						for(int i=1;i<=p;i++)cout<<"1 ";
						cout<<"\n";
						return;
					}
				}else{
					// L 0 R 1
					if(can(st,l-1,0)&&can(r-n+1,st-1,1)&&cl%3==2){
						YES();
						for(int i=1;i<=p;i++)cout<<"1 ";
						cout<<"\n";
						return;
					}
					// L 1 R 0
					if(can(st,l-1,1)&&can(r-n+1,st-1,0)&&cl%3==1){
						YES();
						for(int i=1;i<=p;i++)cout<<"1 ";
						cout<<"\n";
						return;
					}
				}
			}
			// go right
			int cr=y/2+x-(y%2);
			if(cr%3){
				if(cr==1){
					if(can(st,l-1,0)&&can(r-n+1,st-1,1)){
						YES();
						for(int i=1;i<=p;i++)cout<<"1 ";
						cout<<"\n";
						return;
					}
				}else{
					// L 0 R 1
					if(can(st,l-1,0)&&can(r-n+1,st-1,1)&&cr%3==1){
						YES();
						for(int i=1;i<=p;i++)cout<<"1 ";
						cout<<"\n";
						return;
					}
					// L 1 R 0
					if(can(st,l-1,1)&&can(r-n+1,st-1,0)&&cr%3==0){
						YES();
						for(int i=1;i<=p;i++)cout<<"1 ";
						cout<<"\n";
						return;
					}
				}
			}
		}
		return;
	}
	Cl(dp),Cl(from);
	nxt[n+1].clear();
	for(int i=1;i<=n;i++)
		prv[i]=prv[i-1],leq[i]=prv[i][s[i]],prv[i][s[i]]=i;
	for(int i=n;i>=1;i--)
		nxt[i]=nxt[i+1],req[i]=nxt[i][ss[i]],nxt[i][ss[i]]=i;
	for(int l=1;l<=n;l++){
	Cl(lp);
	dp[l][l-1][0][0][0]=1;
	dp[l][l-1][0][0][1]=1;
	dp[l][l-1][m+1][1][0]=1;
	dp[l][l-1][m+1][1][1]=1;
	lp[l-1][0][0][0]=l-1;
	lp[l-1][0][0][1]=l-1;
	lp[l-1][m+1][1][0]=l-1;
	lp[l-1][m+1][1][1]=l-1;
	// solve d=0
	for(int r=l;r<=n;r++){
		for(int k=0;k<=m+1;k++)for(int q=0;q<2;q++)
			if(leq[r]>l)lp[r][k][0][q]=lp[leq[r]][k][0][q];
		for(int k=1;k<=m;k++)for(int q=0;q<2;q++){
			int p=prv[r][s[r]^b[k]];
			if(p<l)continue;
			const int Ki=k-1;
			while(p>=l&&(r-p==1||(r-p)%3!=q+1||!dp[l][p][Ki][0][q]))
				p=lp[p][Ki][0][q];
			if(dp[l][p][Ki][0][q]){
				dp[l][r][k][0][q]=1;
				from[l][r][k][0][q]=p;
				lp[r][k][0][q]=r;
			}
		}
	}
	// solve d=1
	for(int r=l;r>=1;r--){
		for(int k=0;k<=m+1;k++)for(int q=0;q<2;q++)
			if(req[r]<l&&req[r])lp[r][k][1][q]=lp[req[r]][k][1][q];
		for(int k=1;k<=m;k++)for(int q=0;q<2;q++){
			int p=nxt[r][ss[r]^b[k]];
			if(p>l||!p)continue;
			const int Ki=k+1;
			while(p>0&&p<=l&&(r-p==1||(r-p)%3!=q+1||!dp[l][p][Ki][1][q]))
				p=lp[p][Ki][1][q];
			if(dp[l][p][Ki][1][q]){
				dp[l][r][k][1][q]=1;
				from[l][r][k][1][q]=p;
				lp[r][k][1][q]=r;
			}
		}
	}
	}
	for(int l=1;l<=n+1;l++)for(int r=n;r<n+l;r++)for(int k=1;k<=m;k++)
	for(int st=r-n+1;st<l;st++){
		int x=n-l+1,y=r-n;
		if(!x&&!y)continue;
		// go left
		int cl=x/2+y-(x%2);
		if(cl%3){
			if(cl==1){
				if(dp[st][l-1][k-1][0][1]&&dp[r-n+1][st-1][k+1][1][0]){
					YES();
					go(x,y,0);
					prt(l-1,st,k-1,0,1);
					prt(r-n+1,st-1,k+1,1,0);
					cout<<"\n";
					return;
				}
			}else{
				// L 0 R 1
				if(dp[st][l-1][k-1][0][0]&&dp[r-n+1][st-1][k+1][1][1]&&cl%3==2){
					YES();
					go(x,y,0);
					prt(r-n+1,st-1,k+1,1,1,l-n);
					prt(l-1,st,k-1,0,0);
					cout<<"\n";
					return;
				}
				// L 1 R 0
				if(dp[st][l-1][k-1][0][1]&&dp[r-n+1][st-1][k+1][1][0]&&cl%3==1){
					YES();
					go(x,y,0);
					prt(l-1,st,k-1,0,1);
					prt(r-n+1,st-1,k+1,1,0,l-n);
					cout<<"\n";
					return;
				}
			}
		}
		// go right
		int cr=y/2+x-(y%2);
		if(cr%3){
			if(cr==1){
				if(dp[st][l-1][k-1][0][0]&&dp[r-n+1][st-1][k+1][1][1]){
					YES();
					go(x,y,1);
					prt(r-n+1,st-1,k+1,1,1);
					prt(l-1,st,k-1,0,0);
					cout<<"\n";
					return;
				}
			}else{
				// L 0 R 1
				if(dp[st][l-1][k-1][0][0]&&dp[r-n+1][st-1][k+1][1][1]&&cr%3==1){
					YES();
					go(x,y,1);
					prt(r-n+1,st-1,k+1,1,1);
					prt(l-1,st,k-1,0,0,r+n);
					cout<<"\n";
					return;
				}
				// L 1 R 0
				if(dp[st][l-1][k-1][0][1]&&dp[r-n+1][st-1][k+1][1][0]&&cr%3==0){
					YES();
					go(x,y,1);
					prt(l-1,st,k-1,0,1,r+n);
					prt(r-n+1,st-1,k+1,1,0);
					cout<<"\n";
					return;
				}
			}
		}
	}
	NO();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	__INIT__();
	int T;DC?cin>>cid>>T,1:T=1;
	for(int i=1;i<=T;i++)__SOLVE__();
	return 0;
}