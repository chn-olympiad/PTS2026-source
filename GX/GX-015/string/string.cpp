#include<bits/stdc++.h>
using namespace std;
const int N=205,inf=1e9+5,MAXN=4e4+5,M=505,K=2e3+5;
int idx,T;
int n,k;
string s,ans;
int ansl;
namespace s1{
unordered_map<string,int> mem;
void clear(){
	ansl=inf;
	mem.clear();
}
void dfs(int dep,string t,int cnt){
	if(mem.find(t)==mem.end()) mem[t]=1;
	else{
		//cout<<"t="<<t<<"\n";
		return;
	}
	//cout<<dep+n<<"\n";
	if(dep+n>=15){
		return;
	}
	string tt=t,temp;
	int del;

	del=0;
	reverse(t.begin(),t.end());
	t.push_back('0');
	reverse(t.begin(),t.end());//front 0
	temp=t;
	for(int r=0;r<dep+n+1;r++){
		if(temp<s) del++; 
		temp.pop_back();
	}
	if(cnt+del<k){
		dfs(dep+1,t,cnt+del);
	}
	else if(cnt+del==k){
		if(t.length()<ansl){
			ans=t;
			ansl=t.length();
		}
		return;
	}

	t=tt;
	del=0;
	reverse(t.begin(),t.end());
	t.push_back('1');
	reverse(t.begin(),t.end());//front 1
	temp=t;
	for(int r=0;r<dep+n+1;r++){
		if(temp<s) del++; 
		temp.pop_back();
	}
	if(cnt+del<k){
		dfs(dep+1,t,cnt+del);
	}
	else if(cnt+del==k){
		if(t.length()<ansl){
			ans=t;
			ansl=t.length();
		}
		return;
	}

	t=tt;
	del=0;
	t.push_back('0');//back 0
	temp=t;
	for(int l=0;l<dep+n+1;l++){
		if(temp<s) del++;
		reverse(temp.begin(),temp.end());
		temp.pop_back();
		reverse(temp.begin(),temp.end());
	}
	if(cnt+del<k){
		dfs(dep+1,t,cnt+del);
	}
	else if(cnt+del==k){
		if(t.length()<ansl){
			ans=t;
			ansl=t.length();
		}
		return;
	}

	t=tt;
	del=0;
	t.push_back('1');//back 1
	temp=t;
	for(int l=0;l<dep+n+1;l++){
		if(temp<s) del++;
		reverse(temp.begin(),temp.end());
		temp.pop_back();
		reverse(temp.begin(),temp.end());
	}
	if(cnt+del<k){
		dfs(dep+1,t,cnt+del);
	}
	else if(cnt+del==k){
		if(t.length()<ansl){
			ans=t;
			ansl=t.length();
		}
		return;
	}
}
void sub1(){
	while(T--){
		clear();
		cin>>n>>k>>s;
		int cnt=0;
		for(int l=0;l<n;l++){
			string temp="";
			for(int r=l;r<n;r++){
				temp.push_back(s[r]);
				if(temp<s)
					cnt++;
			}
		}
		if(cnt>k){
			cout<<"Impossible\n";
		}
		else if(cnt==k){
			cout<<s<<"\n";
		}
		else{
			dfs(0,s,cnt);
			if(ansl==inf){
				cout<<"Impossible\n";
			}
			else{
				cout<<ans<<"\n";
			}
		}
	}
}	
}
namespace s2{
int f[K],lst[M][K];
int w[M],v[M];
void init(){
	for(int i=1;i<M;i++){
		v[i]=i+1;
		if(i>=n-1) w[i]=(2*i-n+2)*(n-1)/2;
		else w[i]=w[i-1]+i;
		//cout<<"i="<<i<<" "<<w[i]<<" "<<v[i]<<"\n";
	}
}
void sub2(){
	
	while(T--){
		cin>>n>>k>>s;
		ansl=inf;
		init();
		//cout<<"k="<<k<<" w="<<w[n]<<"\n";
		for(int fir=n;fir<M && k-w[fir]>=0;fir++){
			//cout<<"fir="<<fir<<"\n";
			fill(f,f+k+1,inf);
			f[0]=0;
			for(int i=1;i<M;i++){
				for(int j=1;j<=k-w[fir];j++){
					lst[i][j]=j;
					if(j>=w[i]){
						//if(i==1 && j==1) cout<<j-w[i]<<" "<<"i="<<i<<" j="<<j<<" "<<f[j]<<" "<<f[j-w[i]]<<" "<<v[i]<<"\n";
						if(f[j-w[i]]+v[i]<f[j]){
							f[j]=f[j-w[i]]+v[i];
							lst[i][j]=j-w[i];
						}
					}
				}
			}
			int res=f[k-w[fir]]+fir;
			//cout<<"res="<<res<<"\n";
			// for(int i=0;i<=k-w[fir];i++)
			// 	cout<<f[i]<<" ";
			// cout<<"\n";
			if(res<ansl){
				ansl=res;
				string temp="";
				int now=k-w[fir];
				for(int i=M-1;i>=1;){
					if(now!=lst[i][now]){
						//reverse(temp.begin(),temp.end());
						for(int j=1;j<v[i];j++)
							temp.push_back('0');
						temp.push_back('1');
						//reverse(temp.begin(),temp.end());
						now=lst[i][now];
					}
					else i--;
				}
				//reverse(temp.begin(),temp.end());
				for(int i=1;i<=fir;i++)
					temp.push_back('0');
				//reverse(temp.begin(),temp.end());
				ans=temp;
			}
		}
		//cout<<"ansl="<<ansl<<"\n";
		if(ansl==inf)
			cout<<"Impossible\n";
		else
			cout<<ans<<"\n";
	}
}	
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	 ios::sync_with_stdio(false);
	 cin.tie(0),cout.tie(0);
	cin>>idx>>T;
	if(idx>=1 && idx<=3){
		s1::sub1();
	}
	else if(idx>=4 && idx<=6){
		s2::sub2();
	}
	return 0;
}