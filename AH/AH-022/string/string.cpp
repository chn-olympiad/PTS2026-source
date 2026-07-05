#include<bits/stdc++.h>
#define forr(i,a,b) for(int i=(a);i<=(b);i++)
#define roff(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int N=3005;
int T,c,n,k,mxd,a[N];
string s,s1;

bool cmp(string a,string b){
	int l=min(a.size(),b.size());
	forr(i,0,l-1){
		if(a[i]<b[i])return 1;
		if(b[i]<a[i])return 0;
	}
	if(a.size()<b.size())return 1;
	return 0;
}
bool check(string t){
	if(t.size()<s.size())return 0;
	int l1=t.size(),ls=s.size();
	bool flg=0;int cnt=0;
	forr(i,0,l1-ls){
		if(t.substr(i,ls)==s){
			flg=1;
		}
	}
	forr(i,1,l1){
		forr(j,0,l1-i){
			if(cmp(t.substr(j,i),s))cnt++;
		}
	}
	if(!flg)return 0;
	
	return cnt==k;
}
bool dfs(int dp){
	if(dp>mxd){
		return check(s1);
	}int l=s1.size();
	if(l<dp)s1+="1";
	else s1[dp-1]='1';
	
	if(dfs(dp+1))return 1;
	s1[dp-1]='0';
	if(dfs(dp+1))return 1;
	return 0;
}
int cnt[N],f[N],pre[N];
void work(){
	cin>>n>>k>>s;
	if(c<=3){
		forr(i,1,15){
			mxd=i;s1="";
			if(dfs(1)){
				cout<<s1<<endl;return ;
			}
		}
		cout<<"Impossible\n";
		return ;
	}else if(c<=6){
		if(n==1){
			cout<<"Impossible\n";return ;
		}
		forr(i,1,n-1){
			cnt[i]=cnt[i-1]+i;
		}
		int ti=n;
		while(1){
			cnt[ti]=cnt[ti-1]+n-1;
			if(cnt[ti]>=k)break;
			ti++;
		}
		if(k<cnt[n]){
			cout<<"Impossible\n";
			return ;
		}
		forr(i,1,k){f[i]=0x3f3f3f3f;
			int j=1;
			while(j<=ti&&cnt[j]<=i){
				if(cnt[j]==i){
					if(j<=f[i]){
						f[i]=j;pre[i]=j;
					}
				}else{
					if(j+1+f[i-cnt[j]]<f[i]){
						f[i]=f[i-cnt[j]]+j+1;
						pre[i]=j;
					}
				}//if(i==k)cout<<j<<' '<<f[i]<<' '<<f[i-cnt[j]]+j+1<<' '<<cnt[j]<<endl;
				j++;
			}
		}
		//cout<<f[k]<<' '<<pre[k]<<endl;
		while(k){
			forr(i,1,pre[k])cout<<'0';
			k-=cnt[pre[k]];
			if(k)cout<<'1';
		}
		cout<<endl;return ;
	}else if(c<=9){
		if(k<(n+1)*n/2-1){
			cout<<"Impossible\n";
			return ;
		}
		int len=1;
		while(len*(len+1)/2<k)len++;
		while(1){
			forr(i,1,len)a[i]=0;
			int ni=1;
			int tk=k;
			tk-=(len*(len+1))/2;tk=-tk;
			while(ni<=len-n+1){
				if(tk>=(len-ni+1)-n+1){
					tk-=(len-ni+1)-n+1;
					a[ni]=1;
					ni++;
				}else{
					if(ni==1||a[ni-1]==0)ni++;
					else{
						ni+=n;
					}
				}
				if(tk==0)break;
			}
			if(tk==0)break;
			len++;
		}
		roff(i,len,1){
			if(a[i]){
				forr(j,1,n)a[i+j-1]=1;
			}
		}string ss="";
		forr(i,1,len)cout<<a[i];
		cout<<endl;
		return ;
	}
}
signed main(){
	ios::sync_with_stdio(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		work();
	}
	return 0;
}
