#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=255;
int kkksc03,T;
bool op_v[N][N];//op_v[i][j]判定左边i个右边j个是否可以合法地得到左1右0,但是要求最后留在[0,2] 
string op_s[N][N];//并存储方案
string turn(string s){
	string ret;
	for(int i=0;i<s.size();i++)if(s[i]=='1')ret+="2";else ret+="1";
	return ret;
}
void out(string s){for(int i=0;i<s.size();i++)cout<<s[i]<<" ";}
int n,m,a[N],b[N],sX[N];//s是a的前缀xor
int XOR(int l,int r){return sX[r]^sX[l-1];}
bool check_ans(string ans){
	if(ans.size()!=n-m)return 0;
	deque<int>q;for(int i=1;i<=n;i++)q.push_back(a[i]);
	for(int i=0;i<ans.size();i++){
		if(ans[i]=='1'){
			int x=q.front();q.pop_front();
			int y=q.front();q.pop_front();
			q.push_back(x^y);
		}
		else{
			int x=q.back();q.pop_back();
			int y=q.back();q.pop_back();
			q.push_front(x^y);
		}
//		cout<<"round="<<i+1<<","<<ans[i]<<": ";
//		deque<int>p=q;
//		while(p.size()){cout<<p.front();p.pop_front();}
//		cout<<"\n"; 
	}
	for(int i=1;i<=m;i++){
		int x=q.front();q.pop_front();
//		cout<<x<<"\n";
		if(x!=b[i])return 0;
	}return 1;
}
bool check_same(){
	if(n!=m)return 0;
	for(int i=1;i<=n;i++)if(a[i]!=b[i])return 0;
	return 1;
}
void special_B(){
//	for(int i=4;i<=n;i++)for(int j=i;j<=n;j++)for(int k=4;k<=m;k++)if(XOR(i,j)==b[k])cout<<"["<<i<<","<<j<<"]=="<<k<<","<<op_v[j-i+1][0]<<"\n";
	string ans;
	int cnt=0;//欠下的1的个数 
	int i=3,j=3;
	while(j<m){
		if(a[i+1]==a[j+1]){
			if(n-i==m-j){
				for(int k=1;k<=n-i;k++)if(a[i+k]==b[j+k]){
					while(cnt--)ans+="1";
					cout<<"Yes\n";
//					cout<<"OK="<<check_ans(ans)<<"\n";
					out(ans);cout<<"\n";
					return ;
				}
			}
		}
		int k=0;
		if(j<m-1)
			for(int t=i+2;t<=n;t++){
				if(XOR(i+1,t)==b[j+1]&&op_v[t-i][0]){
					k=t;break;
				}
			}
		else
			if(XOR(i+1,n)==b[m]&&op_v[n-i][0])k=n;
		if(!k){
			cout<<"No\n";
			return ;
		}
//		cout<<k-i<<": ";
//		out(turn(op_s[k-i][0]));cout<<"\n";
		ans=turn(op_s[k-i][0])+ans;
		j++;i=k;cnt++;
	}
	while(cnt--)ans+="1";
	cout<<"Yes\n";
//	cout<<"OK="<<check_ans(ans)<<" ";
	out(ans);cout<<"\n";
	return ;
}
void special_CD(){
	if(kkksc03<=16){
		bool A=0,B=0;
		if(a[1]==1&&a[n]==1)A=1;
		if(b[1]==1&&b[n]==1)B=1;
		if(A||B){
			cout<<"No\n";
			return ;
		}
	}
	for(int l=1;l<=n;l++){
		for(int r=1;r<=m;r++){
			if(l-1&&r-1&&a[l-1]==a[r-1])continue;
			int k=0;
			while(a[l+k]==b[r+k])k++;
			if(!k)continue;
		}
	}
}
signed main(){
	op_v[0][2]=1;
	for(int sum=0;sum<=2*N-4;sum++)for(int i=0,j=sum-i;i<=N-2;i++,j--){
		if(j>N-2)continue;
		if(i>=2&&op_v[i-2][j+1])op_v[i][j]=1,op_s[i][j]="1"+op_s[i-2][j+1];
		if(j>=2&&op_v[i+1][j-2])op_v[i][j]=1,op_s[i][j]="2"+op_s[i+1][j-2];
	}
//	for(int i=0;i<=10;i++){for(int j=0;j<=10;j++)cout<<(op_v[i][j]==((i-j+300)%3==1))<<" ";cout<<"\n";}
	ios::sync_with_stdio(false);cin.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>kkksc03>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(check_same()){cout<<"Yes\n\n";continue;}
		for(int i=1;i<=n;i++)sX[i]=sX[i-1]^a[i];sX[n+1]=0;
		if(1<=kkksc03&&kkksc03<=2){
			string ans;
			for(int s=0;s<1<<n-m;s++){
				string str;
				for(int i=1;i<=n-m;i++){
					if((s>>i-1)&1)str+="1";
					else str+="2";
				}
				if(check_ans(str)){
					ans=str;break;
				}
			}
			if(ans.size()){
				cout<<"Yes\n";
				out(ans);cout<<"\n";
			}
			else cout<<"No\n";
			continue;
		}
		if(m==1){if(sX[n]!=b[m])cout<<"No\n";else{cout<<"Yes\n";while(n>m){n--;cout<<"1";}cout<<"\n";}}
		if(m==2){
			op_v[1][0]=1;for(int sum=0;sum<=2*N-4;sum++)for(int i=0,j=sum-i;i<=N-2;i++,j--){
		if(j>N-2)continue;
		if(i>=2&&op_v[i-2][j+1])op_v[i][j]=1,op_s[i][j]="1"+op_s[i-2][j+1];
		if(j>=2&&op_v[i+1][j-2])op_v[i][j]=1,op_s[i][j]="2"+op_s[i+1][j-2];
	}
			string ans;
			for(int l=1;l<=n;l++){
				for(int r=l;r<=n;r++){
					if(l==1&&r==n)continue;
					if(XOR(l,r)==b[1]&&(XOR(1,l-1)^XOR(r+1,n))==b[2]){
						if(op_v[n-r][l-1]&&op_v[r-l+1][0]){
							ans=turn(op_s[n-r][l-1])+op_s[r-l+1][0];
							break;
						}
						if(op_v[l-1][n-r]&&op_v[0][r-l+1]){
							ans=op_s[l-1][n-r]+op_s[0][r-l+1];
							break;
						}
					}
					if(XOR(l,r)==b[2]&&(XOR(1,l-1)^XOR(r+1,n))==b[1]){
						if(op_v[l-1][n-r]&&op_v[r-l+1][0]){
							ans=op_s[l-1][n-r]+turn(op_s[r-l+1][0]);
							break;
						}
						if(op_v[n-r][l-1]&&op_v[0][r-l+1]){
							ans=turn(op_s[n-r][l-1])+turn(op_s[0][r-l+1]);
							break;
						}
					}
				}
			}
			if(ans.size()==0)cout<<"No\n";
			else{
				cout<<"Yes\n";
				out(ans);cout<<"\n";
			}
			continue;
		}
		if(12<=kkksc03&&kkksc03<=21){special_CD();continue;}
		if(7<=kkksc03&&kkksc03<=11){special_B();continue;}
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
/*
0 1
50 5
1 1 1 2 2 2 0 0 0 0 0 0 0 0 0 0 0 0 3 3 5 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 6
*/
/*
i-j = 1 (mod 3)是判断可行性得方略 
*/
/*
0 1
50 5
1 1 1 153679050 389491256 614762126 330646372 1069961504 145615012 284563638 537707342 38514896 107974554 934701792 450187312 188086376 299817464 1068186386 566779234 1026026190 480258186 802551444 937773636 213834788 449377204 330834010 27558012 614488584 996557804 870689654 234553156 363551418 591437136 401676814 461486792 889464658 399797568 726015708 358002328 1061981638 433799254 379250486 959962772 712979366 112572864 422918006 660589512 728724470 372607314 205507758
1 1 1 55589662 278959470
*/
