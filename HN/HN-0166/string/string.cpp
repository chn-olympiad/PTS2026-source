#include <bits/stdc++.h>
using namespace std;
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);--i)
const int NR=2005;
int c,t,n,k,w[NR],f[NR],F[205][NR],lst[NR],Lst[205][NR];
string s,Ans="——____________________________________________";
bool chk(string P,bool flag=0,int cnt=0,int sz=0){
	sz=P.size();
	rep(i,1,sz){
		string now="";
		rep(j,i,sz){now+=P[j-1];
		if(now==s)flag=1;
		if(now<s)cnt++;}
	}
	return flag&&cnt==k;
}
string Min(string x,string y){
	if(x.size()<=y.size())return x;
	return y;
}
void Dfs(string u){
	if(u.size()>15)return;
	if(chk(u))Ans=Min(Ans,u);
	Dfs(u+'0');
	Dfs(u+'1');
}
int calc(int i) {
	if(i<n)return i*(i+1)/2;
	return (n-1)*(i-n+1)+(n-1)*n/2;
}
int balc(int i,int j) {
	if(j<n)return (i+j+i+1)*j/2;
	return (i+1+i+n-1)*(n-1)/2;
}
void work() {
	cin>>n>>k>>s;
	if(c<=3){      
		Ans="___________________________________________";
		Dfs("");
		if(Ans.size()<=15)
		cout<<Ans<<'\n';
	else cout<<"Impossible\n";
	}else if(c>=4&&c<=6) {
		memset(f,0x3f,sizeof(f));
		memset(lst,0,sizeof(lst));
		for(int i=n;calc(i)<=k;i++){
			//cout<<i<<','<<"_\n";
			f[calc(i)]=i;lst[calc(i)]=i;
		}
		rep(i,1,k){
			rep(j,1,k){
				if(calc(i)<=j){
					if(f[j-calc(i)]+i+1<f[j]){
						f[j]=f[j-calc(i)]+i+1;
						lst[j]=i;
					}
				}
			}
		}
		if(!lst[k]){
			cout<<"Impossible\n";
		}else{
			int P=0,_k=k;
			while(_k){
				rep(i,1,lst[_k])cout<<0;
				_k-=calc(lst[_k]);
				if(_k)cout<<1;
			}
			cout<<'\n';
		}
	}else if(c>=7&&c<=9) {
		memset(F,0,sizeof(F));
		memset(Lst,0,sizeof(Lst));
		for(int i=n;balc(0,i)<=k;i++)F[i][balc(i,0)]=Lst[i][balc(i,0)]=i;
		rep(i,1,k){
			rep(s,0,100)
			rep(j,1,k){
				if(balc(i,s)<=j){
					if(F[s][j-balc(i,s)]){
						F[s+i+1][j]=1;
						Lst[s+i+1][j]=i;
					}
				}
			}
		}
		rep(s,0,100){
			if(F[k][s]){
				int _k=k,_s=s;
				while(_k){
					int g=Lst[_k][_s];
					rep(i,1,g)cout<<1;
					_k-=balc(g,_s);_s-=g;
					if(_k){
						_s--;
						cout<<0;
					}
				}cout<<'\n';
				return;
			}
		}
		cout<<"Impossible\n";
	}
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)work();
	return 0;
}