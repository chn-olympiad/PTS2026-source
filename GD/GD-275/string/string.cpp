#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
using namespace std;
typedef long long ll;
const int N=3005;
int C,T,n,K,a[N],v[N],f[N][N];
string s;
void print(int x,int y){
//	cout<<x<<" "<<y<<"\n";
	if(!x)return ;
	if(v[x]==y){
		for(int i=1;i<=x;i++)cout<<0;
		return ;
	}
	for(int i=1;i<x;i++){
		int sum=v[x-i-1];
		if(y-sum>=0&&f[i][y-sum]){
			print(i,y-sum);
			cout<<1;for(int j=i+1;j<x;j++)cout<<0;
			break;
		}
	}
	return ;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>K>>s;
		if(s=="0"){
			cout<<"Impossible\n";
			continue;
		}
		if(C>=4&&C<=6){
			for(int i=1;i<2005;i++){
				v[i]=0;for(int j=1;j<=min(n-1,i);j++)v[i]+=i-j+1;
			}
			if(v[n]>K){
				cout<<"Impossible\n";
				continue;
			}
			bool flag=0;
			memset(f,0,sizeof f);
			for(int i=n;i<=K;i++){
				f[i][v[i]]=1;
				for(int j=n;j<i;j++){
					int sum=v[i-j-1];
					for(int l=0;l+sum<=K;l++){
						f[i][l+sum]|=f[j][l];
					}
				}
//				cout<<i<<": ";for(int j=0;j<=K;j++)if(f[i][j])cout<<j<<" ";cout<<"\n";
				if(f[i][K]){flag=1;/*cout<<i<<": ";*/print(i,K);cout<<"\n";}
				if(flag)break;
			}
			if(!flag)cout<<"Impossible\n";
		}else{
			bool Fl=0;
			for(int len=n;len<=6;len++){
				for(int i=0;i<(1<<len);i++){
					for(int j=1;j<=len;j++)a[j]=((i>>(j-1))&1);
					bool flag=0;int ans=0;
					for(int j=1;j<=len;j++){
						bool Flag=0;int lst=ans;
						for(int k=1;k<=min(n,len-j+1);k++){
							if(Flag||a[j+k-1]<=s[k-1]-'0'){
								if(a[j+k-1]==s[k-1]-'0'){
									if(k==n&&!Flag)ans--,flag=1;
								}else Flag=1;
								ans++;
							}else break;
						}
//						cout<<j<<": "<<ans-lst<<"\n";
						if(Flag&&j+n-1<len)ans+=len-j-n+1;
//						cout<<j<<": "<<ans-lst<<"\n";
					}
//					if(flag){cout<<ans<<"  ";for(int j=1;j<=len;j++)cout<<a[j];cout<<"\n";}
					if(flag&&ans==K){for(int j=1;j<=len;j++)cout<<a[j];cout<<"\n";Fl=1;break;}
				}
				if(Fl)break;
			}
			if(!Fl)cout<<"..\n";
		}
	}
	return 0;
}
