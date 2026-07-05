#include<bits/stdc++.h>

using namespace std;

constexpr int N = 1e3+10;

string s;int n, k;

void solve_1(){
	for(int len = n; len<=15;++len){
		for(int l = 0;l<=len-n;++l){
			int r = len-n-l;
			for(int i = 0; i <(1<<l);++i){
				string kkk = s;
				if(l!=0){
					string t="";
					for(int ii=1,ip=1;ii<=l;++ii,ip<<=1){
						if(ip&i)t=t+"1";
						else t=t+"0";
					}
					kkk=t+kkk;
				}
				for(int j = 0; j<(1<<r);++j){
					if(r!=0){
						string tt="";
						for(int jj=1,jp=1;jj<=r;++jj,jp<<=1){
							if(jp&j)tt=tt+"1";
							else tt=tt+"0";
						}
						kkk=kkk+tt;
					}
					
					int cnt = 0;
					bool flag=false;
						for(int pp=0;pp<len;++pp){
							for(int tk = pp,ts=0;ts<n&&tk<len;ts++,tk++){
								if(kkk[tk]<s[ts]){
									cnt=cnt+ts+1;
									if(cnt>k){
										flag=true;
										break;
									}
									
								}else if(kkk[tk]>s[ts]){
									break;
								}
							}
							if(flag)break;
						}
					if(l==1&&i==0&&len-n==1)cout<<cnt<<"hh\n";
					if(cnt==k){
						cout<<kkk<<'\n';
						return;
					}
				}
			}
		}
	}
	cout<<"Impossible\n";
}

int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		solve_1();
	}
	return 0;
}
