#include<bits/stdc++.h>
using namespace std;
const int maxn=2003;
int c,t;
int n,k;
string s,ans,hac;
//性质A
bool work(string t){
	bool flag=0;
	int res=0;
	for(int i=0;i<t.size();i++){
		for(int j=1;i+j-1<t.size();j++){
			string x=t.substr(i,j);
			if(x==s)flag=1;
			if(x<s)res++;
		}
	}
	if(!flag)return 0;
	return res==k;
}
void dfs(string t){
	if(t.size()>15)return;
	if(t.size()>=s.size()){
		if(work(t)&&t.size()<ans.size()){
			ans=t;
			return;
		}
	}
	dfs(t+'0');
	dfs(t+'1');
	return;
}
//性质B
int getnum(string x,string y){
	int res=0;
	for(int i=0;i<x.size();i++){
		for(int j=1;i+j-1<x.size();j++){
			string z=x.substr(i,j);
			if(z<y)res++;
		}
	}
	return res;
}
//性质C

//性质D
int tac(int x,int y){
	if(x>y)return 0;
	return (x+y)*(y-x+1)/2; 
}
//暴力
bool vis=0;
void force(){
	vis=0;
	queue<string>q;
	q.push("1");q.push("0");
	while(!q.empty()){
		string u=q.front();q.pop();
		for(int i=0;i<=u.size();i++){
			int l1=i,l2=u.size()-i;
			string v=u.substr(0,l1)+s+u.substr(i,l2);
			if(work(v)){
				vis=1;
				ans=v;
				break;
			}
		}
		if(vis||u.size()>k+1)break;
		q.push(u+"0");q.push(u+"1");
	}
} 
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	if(c>=1&&c<=3){
		while(t--){
			ans=hac="1111111111111111";
			cin>>n>>k>>s;
			dfs("1");
			dfs("0");
			if(ans==hac)cout<<"Impossible"<<endl;
			else cout<<ans<<endl;
		}
	}
	else if(c>=4&&c<=6){
		while(t--){
			cin>>n>>k>>s;
			string x=s;
			int res=0,flag=0;
			while(getnum(x,s)<k){
				x=x+"0";
			}
			if(getnum(x,s)==k)cout<<x;
			else cout<<"Impossible"<<endl;
		}
	}
	else if(c>=10&&c<=12){
		while(t--){
			cin>>n>>k>>s;
			ans=hac="1"+s;
			k-=getnum(s,s);
			for(int i=0;i<=k;i++){
				int res=k-tac(n+1,n+i);
				int cnt=0;
				while(res>0){
					cnt++;
					res-=(cnt+i);
				}
				if(res==0){
					string x=s;
					for(int j=1;j<=i;j++)x="0"+x;
					for(int j=1;j<=cnt;j++)x=x+"0";
					if(x<ans)ans=x;
				}
			}
			if(ans==hac)cout<<"Impossible"<<endl;
			else cout<<ans<<endl;
		}
	}
	else{
		while(t--){
			ans=hac="0";
			cin>>n>>k>>s;
			force();
			if(ans!=hac)cout<<ans<<endl;
			else cout<<"Impossible"<<endl;
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
} 
