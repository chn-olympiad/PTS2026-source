#include<bits/stdc++.h>
using namespace std;
long long c,t,n,k,sum,sumne;
bool ff;
string s,now,sx,sne;
struct node{
	string x;
	long long ans;
};
queue<node> q;
long long suan(string c){
	long long sumc=0;
	for(long long len=1;len<c.size();len++){
		for(long long i=1;i+len-1<c.size();i++){
			
			now=c.substr(i,len);
		//	cout<<now<<'\n';
			now=' '+now;
			if(now<s){
				sumc++;
			}
		}
	}
	return sumc;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		ff=0;
		cin>>n>>k;
		cin>>s;
		if(n==1&&s[0]=='0'&&k>=1){
			ff=1;
			puts("Impossible");
			continue;
		}
		s=' '+s;
		sum=0;
		//int cnt=0;
		while(!q.empty())q.pop();
		sum=suan(s);
		//cout<<sum<<'\n';
		if(sum>k){
			ff=1;
			puts("Impossible");
			continue;
		}
		q.push({s,sum});
		while(!q.empty()){
			//cnt++;
			node sn=q.front();
			q.pop();
			//cout<<sn.x<<' '<<sn.ans<<'\n';
		//	if(cnt>100000)exit(0);
			if(sn.ans>k)continue;
			if(sn.ans==k){
				ff=1;
				sn.x.erase(0,1);
				cout<<sn.x<<'\n';
				break;
			}
			if(sn.ans<k){
				sx=sn.x;
				sx.erase(0,1);
				
				sne='0'+sx;
				sne=' '+sne;
			//	cout<<"*"<<sne<<'\n';
				sumne=suan(sne);
				if(sumne<=k){
					q.push({sne,sumne});
				}
				sne='1'+sx;
				sne=' '+sne;
				//cout<<"*"<<sx<<' '<<sne<<'\n';
				sumne=suan(sne);
				if(sumne<=k){
					q.push({sne,sumne});
				}
				sne=sx+'0';
				sne=' '+sne;
				sumne=suan(sne);
				if(sumne<=k){
					q.push({sne,sumne});
				}
				sne=sx+'1';
				sne=' '+sne;
				sumne=suan(sne);
				if(sumne<=k){
					q.push({sne,sumne});
				}
			}
		}
		if(!ff){
			puts("Impossible");
			continue;
		}
	}
	return 0;
} 
