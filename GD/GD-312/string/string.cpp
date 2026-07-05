#include<bits/stdc++.h>
using namespace std;

int n,k,cnt=0,i,j,dp[2010],a[2010],p[2010],to[2010],res;
string s,s2,v[20];

int check(string s){
	int cnt=0;
	int n=s.size();
	s=' '+s;
	for(int i = 1;i <= n;i++){
		string s1="";
		for(int j = i;j <= n;j++){
			s1+=s[j];
			cnt+=(s1<s2);
		}
	}
	return cnt;
}

void dfs2(int x,string s){
	if(x>j){
		if(check(s)==k)v[i+j]=s;
		return;
	}
	dfs2(x+1,s+'0');
	dfs2(x+1,s+'1');
}

void dfs(int x,string s){
	if(x>i){
		dfs2(1,s);
		return;
	}
	dfs(x+1,'0'+s);
	dfs(x+1,'1'+s);
}

void bfs(){
	for(i = 0;i <= 15-s2.size();i++){
		for(j = 0;j <= 15-i-s2.size();j++){
			dfs(1,s2);
		}
	}
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout); 
	int c,t;
	cin>>c>>t;
	if(c>=1&&c<=3){
		while(t--){
			cin>>n>>k>>s;
			for(int i = 0;i <= 15;i++)v[i]="";
			s2=s;
			cnt=check(s);
			if(s=="0"||cnt>k){
				cout<<"Impossible\n";
				continue;
			}
			if(cnt==k){
				cout<<s2<<'\n';
				continue;
			}
			bfs();
			for(int i = 0;i <= 15;i++) if(v[i]!=""){
				cout<<v[i]<<'\n';
				break;
			}
		}
	}
	else if(c>=4&&c<=6){
		while(t--){
			cin>>n>>k>>s;
			s2=s;
			res=0;
			cnt=check(s);
			if(s=="0"||cnt>k){
				cout<<"Impossible\n";
				continue;
			}
			if(cnt==k){
				cout<<s2<<'\n';
				continue;
			}
			for(int i = 1;i < n-1;i++){
				a[i]=i*(i+1)/2;
				p[i]=i+1;
			}
			a[n-1]=n-1;
			p[n-1]=1;
			memset(dp,0x3f,sizeof(dp));
			dp[0]=0;
			for(int i = 1;i <= k-cnt;i++){
				for(int j = 1;j <= n-1;j++){
					if(i>=a[j]){
						if(dp[i]>dp[i-a[j]]+p[j]){
							dp[i]=dp[i-a[j]]+p[j];
							to[i]=j;
						}
					}
				}
				if(to[i]==n-1) res++;
			}
			cout<<s;
			for(int i = 1;i <= res;i++) cout<<0; 
			int m=k-cnt;
			while(m){
				int l=to[m];
				if(l!=n-1){
					cout<<1;
					for(int i = 1;i <= l;i++) cout<<0;
				}m=m-a[l];
			}cout<<'\n';
		}
	}else if(c>=7&&c<=9){
		while(t--){
			cin>>n>>k>>s;
			s2=s;
			res=0;
			cnt=check(s);
			if(s=="0"||cnt>k){
				cout<<"Impossible\n";
				continue;
			}
			if(cnt==k){
				cout<<s2<<'\n';
				continue;
			}
			int l=2*(k+1),tmp=sqrt(l),b;
			if(tmp*(tmp+1)<l) tmp++;
			b=(tmp*(tmp+1)-l)/2+1;
			if(tmp-n>=b-1){
				for(int i = 1;i <= tmp-b+1-n;i++)cout<<0;
				cout<<s;
				for(int i = 1;i <= b-1;i++) cout<<0; 
			}else if(b%2&&tmp-n-1>=b/2-1){
				for(int i = 1;i <= tmp-b/2+1-n;i++)cout<<0;
				cout<<s<<1;
				for(int i = 1;i <= b/2-1;i++) cout<<0;
			}else if(b%3==0&&tmp-n-2>=b/3-2){
				for(int i = 1;i <= tmp-b/3+2-n;i++)cout<<0;
				cout<<s<<11;
				for(int i = 1;i <= b/3-2;i++) cout<<0;
			}
			cout<<'\n';
		}
	}
	return 0;
}

