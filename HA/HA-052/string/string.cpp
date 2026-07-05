#include<bits/stdc++.h>
using namespace std;
int c,T;
int n,k;
string s;
int dp[30010];
int f[30010];
void sol2(){
	k-=(n+1)*n/2-1;
	if(k==0){
		cout << s;
		return;
	}else if(k<0){
		cout << "Impossible\n";
		return;
	}
	dp[0]=0;
	f[0]=0;
	for(int i=1;i<=k;++i){
		dp[i]=1e9;
		f[i]=0;
	}
	for(int i=0;i<=k;++i){
		if(dp[i]==1e9){
			continue;
		}
		if(dp[i]+1<dp[i+n-1]){
			dp[i+n-1]=dp[i]+1;
			f[i+n-1]=1;
		}
		for(int j=2;j<=n-1;++j){
			int add=j*(j-1)/2;
			if(i+add<=k && dp[i]+j<dp[i+add]){
				dp[i+add]=dp[i]+j;
				f[i+add]=j;
			}
		}
	}
	if(dp[k]==1e9){
		cout << "Impossible\n";
		return;
	} 
	string t="";
	int now=k;
	while(now>0){
		if(f[now]==1){
			t+='0';
			now-=n-1;
			continue;
		}
		s+='1';
		for(int i=1;i<=f[now]-1;++i){
			s+='0';
		}
		now-=f[now]*(f[now]-1)/2;
	}
	t+=s;
	cout << t << '\n';
	return;
}

int t[20],pd=0;
int pt[20];
int ss[20];
void check(int len){
	int ret=1;
	for(int st=1;st<=len-n+1;++st){
		int nt=1;
		for(int ll=st;ll<=st+n-1;++ll){
			if(t[ll]!=ss[ll-st+1]){
				nt=0;
				break;
			}
		}
		if(nt){
			ret=0;
			break;
		}
	}
	if(ret) return;
	int nowk=0;
	for(int st=1;st<=len;++st){
		for(int en=st;en-st+1<=n && en<=len;++en){
			if(t[en]<ss[en-st+1]){
				nowk+=len-en+1;
				break;
			}else if(t[en]>ss[en-st+1]){
				break;
			}else if(en-st+1<n){
				++nowk;
			}
		}
	}
	if(nowk==k){
		pd=1;
		for(int i=1;i<=len;++i){
			pt[i]=t[i];
		}
	}
	return;
}

void dfs1(int k1,int len){
	if(k1==len+1){
		check(len);
		return;
	}
	t[k1]=1;
	dfs1(k1+1,len);
	if(pd) return; 
	t[k1]=0;
	dfs1(k1+1,len);
	return;
}

void sol1(){
	int len;
	for(len=n;len<=15;++len){
		dfs1(1,len);
		if(pd) break;
	}
	if(!pd){
		cout << "Impossible\n";
		return;
	}
	for(int i=1;i<=len;++i){
		cout << pt[i];
	}
	cout << '\n';
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> c >> T;
	while(T-->0){
		cin >> n >> k;
		cin >> s;
		string ttt=s;
		s=' '+s;
		if(c<=3){
			for(int i=1;i<=n;++i){
				ss[i]=s[i]-'0';
			}
			pd=0;
			sol1();
		}else if(4<=c && c<=6){
			s=ttt;
			sol2();
		}else{
			cout << "Impossible\n";
		}
	}

	return 0;
}
//final ver.
