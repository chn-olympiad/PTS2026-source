#include<bits/stdc++.h>
using namespace std;
int c,T,n,k,ln,p,t;
string str,ss;
struct qq{
	string st;
	int ll,ct;
};
queue<qq>q;
map<string,bool>mp; 
inline int ck(string s,int len){
	int as=0;
	for(int l=0;l<len;l++){
		string p=(s[l]=='1'?"1":"0");
		if(p<str) as++;
		for(int r=l+1;r<len;r++){
			p+=(s[r]=='1'?"1":"0");
			if(p<str) as++;
			else break;
		}
	}
	return as;
}
inline bool bj(string s1,string s2){
	int n=s1.size(),m=s2.size();
	for(int i=0;i<min(n,m);i++){
		if(s1[i]<s2[i]) return true;
	}
	return n<m;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin>>c>>T;
	if(4<=c&&c<=6){
		while(T--){
			cin>>n>>k;
			cin>>str;
			k-=n*(n-1)/2+n-1;
			if(k<0){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<k/(n-1);i++) cout<<"0";
			cout<<str;
			k=k%(n-1)+n-1;
			if(k==n-1) cout<<"0";
			else{
				while(k){
					cout<<1;
					for(int i=1;i<n;i++){
						if(k>=i) k-=i,cout<<0; 
						else break; 
					} 
				}
			}
			cout<<"\n";
		}
		return 0;
	}else if(7<=c&&c<=9){
		while(T--){
			cin>>n>>k;
			cin>>str;
			k-=n*(n-1)/2+n-1;
			if(k<0){
				cout<<"Impossible\n";
				continue;
			}
			ln=n;
			while(1){
				ln++;
				if(k>=ln) k-=ln,cout<<0;
				else break;
			}
			cout<<str;
			for(int i=1;i<k/n;i++) cout<<"0";
			k=k%n+n;
			if(k==n) cout<<"0";
			else{
				while(k){
					cout<<0;
					for(int i=1;i<n;i++){
						if(k>=i) k-=i,cout<<1; 
						else break; 
					} 
				}
			}
			cout<<"\n";
		}
		return 0;
	}
	while(T--){
		cin>>n>>k>>str,p=0;
		mp.clear();
		while(!q.empty()) q.pop();
		q.push({str,n,ck(str,n)});
		while(!q.empty()){
			ss=q.front().st;
			ln=q.front().ll;
			t=q.front().ct;
			q.pop();
			if(t==k){
				p=1;
				cout<<ss<<"\n";
				break;
			}
			if(ln>=15){
				continue;
			}
			string ps="0"+ss;
			int pp=1,ppss=0;
			for(int i=0;i<n;i++){
				if(str[i]<ps[i]){
					ppss=i;
					pp=0;
					break;
				}else if(str[i]>ps[i]){
					pp=2;
					break;
				}
			}
			if(pp==2&&t+ln-1<=k&&!mp[ps]) mp[ps]=1,q.push({ps,ln+1,t+ln+1});
			else if(pp==1&&t+n-1<=k&&!mp[ps]) mp[ps]=1,q.push({ps,ln+1,t+n-1});
			else if(pp==0&&t+ppss<=k&&!mp[ps]) mp[ps]=1,q.push({ps,ln+1,t+ppss});
			ps="1"+ss;
			pp=1;
			for(int i=0;i<n;i++){
				if(str[i]<ps[i]){
					ppss=i;
					pp=0;
					break;
				}else if(str[i]>ps[i]){
					pp=2;
					break;
				}
			}
			if(pp==2&&t+ln-1<=k&&!mp[ps]) mp[ps]=1,q.push({ps,ln+1,t+ln+1});
			else if(pp==1&&t+n-1<=k&&!mp[ps]) mp[ps]=1,q.push({ps,ln+1,t+n-1});
			else if(pp==0&&t+ppss<=k&&!mp[ps]) mp[ps]=1,q.push({ps,ln+1,t+ppss});
			ps=ss+"0";
			pp=1;
			string pps="0";
			int aaa=0;
			if(pps<str) aaa++;
			for(int i=ln-1;i>=0;i--){
				pps=(ss[i]=='1'?"1":"0")+pps;
				if(bj(pps,str)) aaa++;
			}
			if(t+aaa-1<=k&&!mp[ps]) mp[ps]=1,q.push({ps,ln+1,aaa});
			ps=ss+"0";
			pp=1;
			pps="0";
			aaa=0;
			if(pps<str) aaa++;
			for(int i=ln-1;i>=0;i--){
				pps=(ss[i]=='1'?"1":"0")+pps;
				if(bj(pps,str)) aaa++;
			}
			if(t+aaa-1<=k&&!mp[ps]) mp[ps]=1,q.push({ps,ln+1,aaa});
		}
		if(!p) cout<<"Impossible\n";
	}
	return 0;
}
