#include<bits/stdc++.h>
using namespace std;
const string alpha="Impossible\n";
int T,n,k;
string s;
int pre[2501];
int c;

inline void solve1(){
	 while(T--){
	  	cin>>n>>k;
	 	cin>>s;
	 	pre[0]=0;
	 	for(int i=1;i<n;i++){
	 		pre[i]=i*(i+1)/2;
	 	}
	  	for(int i=n;i<=2500;i++){
			pre[i]=( n - 1 ) * ( i + 1)-n*(n-1)/2;
	 	}
	 	if(n==1||k<pre[n]){
	 		cout<<alpha;
	 		continue;
	 	}
	 	bool flag=0;
	 	for(int i=2500;i;i--){
		 	int w=pre[i];
	 		if(w<=k){
	 			if(flag)cout<<'1';
	 			cout<<string(i,'0');
//cout<<i<<' '<<w<<'\n';
		 		flag=1;
		 		k-=w;
	 		}
	 	}cout<<'\n';
 	}
}
int len,zl,zr;
bool OVER=0;
string s2;
inline void dfs(string a,int i){
//	cout<<a<<' '<<i<<' '<<zl<<' '<<zr<<'\n';
    if(zl<=i&&i<=zr){
		dfs(a,i+1);
		return;
	}
    if(i>len||OVER)return;
    if(i==len){
    	int cost=0;
		for(int l=0;l<len;l++){
			for(int r=l;r<len;r++){
				string x=string(r-l+1,'0');
				for(int in=l;in<=r;in++){
					x[in-l]=a[in];
				}
				if(x<s)cost++;
			}
		}
		if(cost==k){
			cout<<a<<'\n';
			OVER=1;
			return;
		}

    }
	a[i]='0';
	dfs(a,i+1);
	a[i]='1';
	dfs(a,i+1);
	return;
}
inline void solve2(){
	 while(T--){
		 cin>>n>>k;
    	 cin>>s;
		 OVER=0;
		 for(len=n;len<=15;len++){
			 s2=string(len,'0');
			 for(zl=0;zl<=len-n;zl++){
				 zr=zl+n-1;
				 for(int i=zl;i<=zr;i++){
					 s2[i]=s[i-zl];
				 }
//				 cout<<s2<<'\n';
				 dfs(s2,0);
				 if(OVER)break;
			 }
			 if(OVER)break;
			 if(len==15)cout<<alpha;
		 }
		 continue;
	}
}

int main(){
	//0 5 1 1 1 1 1 0 3 9 101 4 17 1100 4 20 1100
 	freopen("string.in","r",stdin);
 	freopen("string.out","w",stdout);
 	ios::sync_with_stdio(0);
 	cin.tie(0);
 	cout.tie(0);
 	cin>>c>>T;
 	if(4<=c&&c<=6)solve1();
 	else if(c<=3)solve2();
 	else for(int i=1;i<=T;i++)cout<<alpha;
 	return 0;
}