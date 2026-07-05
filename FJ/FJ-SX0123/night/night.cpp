#include<bits/stdc++.h>
using namespace std;
int read(){
	int x=0,f=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c<='9'&&c>='0'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*f;
}
int a[260],b[260],n,m;
string ans;
bool ansb=0;
void yz(string s){
	deque<int> q;
	for(int i=1;i<=n;i++){
		q.push_back(a[i]);
	}
	for(int i=0;i<s.size();i++){
		int alk,ale;
		if(s[i]=='1'){
			alk=q.front();
			q.pop_front();
			ale=q.front();
			q.pop_front();
			q.push_back(alk^ale);
		}
		else{
			alk=q.back();
			q.pop_back();
			ale=q.back();
			q.pop_back();
			q.push_front(alk^ale);
		}
	}
	for(int i=1;i<=m;i++){
		if(b[i]!=q.front()) return;
		q.pop_front();
	}
	ansb=1;
	cout<<"Yes\n";
	for(int i=0;i<s.size();i++){
		cout<<s[i]<<" ";
	}
	cout<<"\n";
}
void mg(string s){
	if(ansb==1) return;
	if(s.size()==n-m){
		yz(s);
		return;
	}
	mg(s+'1');
	mg(s+'2');
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	c=read(),t=read();
	while(t--){
		ansb=0;
		n=read(),m=read();
		for(int i=1;i<=n;i++){
			a[i]=read();
		}
		for(int i=1;i<=m;i++){
			b[i]=read();
		}
		if(c<=2){
			mg("");
			if(ansb==0) cout<<"No\n";
		}
		else if(m==1){
			int asn=0;
			for(int i=1;i<=n;i++){
				asn^=a[i];
			}
			if(asn==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					cout<<"1 ";
				}
				cout<<"\n";
			}
			else cout<<"No";
		}
		else if(m==2){
			int asn=0,asnn=0;
			bool bbb=0;
			for(int i=0;i<=n-m;i++){
				for(int j=1;j<=i;j++){
					asn=asn^a[j];
				}
				for(int j=i+1;j<=n-m;j++){
					asnn^=a[j];
				}
				if((asn==b[1]&&asnn==b[2])||(asn==b[2]&&asnn==b[1])){
					bbb=1;
					cout<<"Yes\n";
					for(int k=1;k<=i;k++){
						cout<<"1 ";
					}
					for(int k=i+1;k<=n-m;k++){
						cout<<"2 ";
					}
					cout<<"\n";
					break;
				}
			}
			if(bbb==0) cout<<"No\n";
		}
		
	}
	return 0;
}
