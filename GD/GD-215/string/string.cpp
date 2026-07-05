#include<bits/stdc++.h>
using namespace std;
#define int long long
void file(string x){
	freopen((x+".in").data(),"r",stdin);
	freopen((x+".out").data(),"w",stdout);
}

signed main(){
	file("string");
	int c,T;cin>>c>>T;
	while(T--){
		int n,k;cin>>n>>k;
		string s;cin>>s;
		for(int l=s.size();l<=16;++l){
			for(int i=0;i<(1<<l);++i){
				bitset<16>x(i);
				string t=x.to_string().substr(16-l);
				bool ok=0;
				for(int j=0;j+s.size()<=l;++j)
					if(t.substr(j,j+s.size())==s){
						ok=1;break;
					}
				if(!ok)continue;
				int c=0;
				for(int x=0;x<t.size();++x){
					string sub;
					for(int y=x;y<t.size();++y){
						sub+=t[y];
						if(sub<s)++c;
						if(c>k)goto ju;
					}
				}
				ju:
				if(c==k){
					cout<<t<<endl;
					goto ed;
				}
			}
		}
		cout<<"Impossible"<<endl;
		ed:;
	}
	return 0;
}
