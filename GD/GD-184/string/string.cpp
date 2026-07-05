#include<bits/stdc++.h>
using namespace std;
//bool st;
const int N=55,M=2005;
int c,T,n,m;
string s;
bool chk(string t){
	if(t.find(s)==string::npos) return false;
	int cnt=0;
	for(int i=0;i<(int)t.size();i++){
		string p="";
		for(int j=i;j<(int)t.size();j++){
			p+=t[j];
			if(p<s) cnt++;
//			else cout<<p<<endl;
		}
	}
//	cout<<"YWL"<<cnt<<endl;
	return cnt==m;
}
namespace subtaskA{
	string t;
	void sol(){
		for(int l=n;l<=15;l++){
			t.resize(l);
			for(int S=0;S<(1<<l);S++){
				for(int i=0;i<l;i++){
					if((S>>i)&1) t[i]='1';
					else t[i]='0';
				}
				if(chk(t)){
					cout<<t<<endl;
					return ;
				}
			}
		}
		cout<<"Impossible"<<endl;
	}
}
namespace subtaskB{
	int S[M],f[M][M][2],ch[M][M][2][3];
	string ans;
	//S[i]=C(i,1)+C(i,2)+...+C(i,n-1)
	//f_{i,0/1} 表示和为 i，是否有大于 1 的连续段的最小长度
	void dfs(int i,int j,int o){
		if(!ch[i][j][o][0]) return ;
		dfs(ch[i][j][o][0]-1,j-S[ch[i][j][o][0]],ch[i][j][o][1]);
		for(int k=1;k<=ch[i][j][o][0];k++) ans+="0";
		ans+="1";
	}
	void sol(){
		memset(f,9,sizeof(f));
		memset(ch,0,sizeof(ch));
		f[0][0][0]=0;
		int np=0;
		for(int i=1;i<=m;i++){
			bool is=false;
			S[i]=0;
			for(int j=1;j<=min(i,n-1);j++){
				S[i]+=i-j+1;
				if(S[i]>m){is=true;break;}
			}
			if(is) break;
			np=i;
			for(int j=0;j<=m;j++){
				for(int k=0;k<=1;k++){
					f[i][j][k]=f[i-1][j][k];
					ch[i][j][k][0]=ch[i-1][j][k][0];
					ch[i][j][k][1]=ch[i-1][j][k][1];
				}
			}
			for(int j=0;S[i]+j<=m;j++){
				for(int k=0;k<=1;k++){
					if(f[i-1][j][k]+i+1<f[i][j+S[i]][k]){
						f[i][j+S[i]][k]=f[i-1][j][k]+i+1;
						ch[i][j+S[i]][k][0]=i;
						ch[i][j+S[i]][k][1]=k;
					}
				}
				if(i>=n){
					if(f[i-1][j][0]+i+1<f[i][j+S[i]][1]){
						f[i][j+S[i]][1]=f[i-1][j][0]+i+1;
						ch[i][j+S[i]][1][0]=i;
						ch[i][j+S[i]][1][1]=0;
					}
				}
			}
		}
		if(f[np][m][1]==f[0][m+1][0]){
			cout<<"Impossible"<<endl;
			return ;
		}
		ans="";
		dfs(np,m,1);
		ans.pop_back();
//		cout<<chk(ans)<<endl;
//		cout<<"Min:"<<f[np][m][1]-1<<endl;
//		assert(chk(ans));
		cout<<ans<<endl;
	}
}
namespace subtaskC{
	int Ai,Aj,Ak;
	string ans;
	bool is,f[N<<1][N<<1][5000][2];//f_{i,j,k,0/1} 表示取到倒数第 i 个，连续段长为 j，现在总和为 k，是否包含的可能行
	long long str[N<<1][N<<1][5000][2];
	void sol(){
		memset(f,false,sizeof(f));
		memset(str,0,sizeof(str));
		is=false;
		f[0][0][0][0]=true;
		for(int i=0;i<=100;i++){
			for(int j=n;j<=i;j++){
				for(int k=0;k<=m;k++){
					if(!f[i][j][k][0]) continue;
					f[i][j][k][1]=true;
					str[i][j][k][1]=str[i][j][k][0];
				}
			}
			for(int j=0;j<=i;j++){
				for(int k=0;k<=i*(i-1)/2;k++){
					if(f[i][j][k][1]&&k+m==i*(i+1)/2){
						Ai=i,Aj=j,Ak=k,is=true;
						break;
					}
					for(int t=0;t<=1;t++){
						if(!f[i][j][k][t]) continue;
						f[i+1][0][k][t]=true;//选 0，没有贡献
						str[i+1][0][k][t]=str[i][j][k][t]<<1;
						if(j+1<n){
							f[i+1][j+1][k][t]=true;//选 1 但是还没达到长度，没有贡献
							str[i+1][j+1][k][t]=str[i][j][k][t]<<1|1;
						}else if(k+i-n+2<5000){
							f[i+1][j+1][k+i-n+2][t]=true;//选 1 且达到长度了
							str[i+1][j+1][k+i-n+2][t]=str[i][j][k][t]<<1|1;
						}
					}
				}
				if(is) break;
			}
			if(is) break;
		}
		if(!is){
			cout<<"Impossible"<<endl;
			return ;
		}
//		cout<<"YWL:"<<Ai<<' '<<Aj<<' '<<Ak<<endl;
//		cout<<Ai*(Ai+1)/2-Ak<<endl;
		long long Ans=str[Ai][Aj][Ak][1];
		ans="";
		for(int i=Ai-1;~i;i--){
			if((Ans>>i)&1) ans+="1";
			else ans+="0";
		}
		reverse(ans.begin(),ans.end());
//		cout<<chk(ans)<<endl;
//		assert(chk(ans));
		cout<<ans<<endl;
	}
}
void solve(){
	cin>>n>>m>>s;
	if(1<=c&&c<=3) subtaskA::sol();
	else if(4<=c&&c<=6) subtaskB::sol();
	else if(7<=c&&c<=9) subtaskC::sol();
}
//bool ed;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	cout<<((&st)-(&ed))/1024/1024<<endl;
	cin>>c>>T;
	while(T--) solve();
	return 0;
}
