#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define db double
#define i128 __int128
#define ui unsigned int
#define ull unsigned long long
#define ui128 unsigned __int128

mt19937 rng_32(time(0));
mt19937_64 rng_64(time(0));
ull X=rng_64();
ull rng(ull x){
	x^=X;
	x^=x<<13;
	x^=x>>7;
	x^=x<<17;
	x^=X;
	return x;
}

const int N=500;
//const int N=200; 
int n,K;
int subtask,T;
int a[N+10];
int n_2,b[N+10];

/*bool comp:*/
int n_3,c[N+10];

int calc(){//c<a?
	for(int i=1;i<=min(n,n_3);i++){
		if(c[i]<a[i]) return -1;
		else if(c[i]>a[i]) return 1;
	}
	if(n_3>n) return 1;//in example 1.1:10>1,so 
	else if(n_3<n) return -1;
	else return 0;
}
bool check(){
	int tot=0;
	bool is0=false;
	for(int l=1;l<=n_2;l++)
		for(int r=l;r<=n_2;r++){
			n_3=0;
			for(int i=l;i<=r;i++) c[++n_3]=b[i];
			int now=calc();//c<a -> -1;c=a -> 0;else 1.
			is0|=(now==0);
			tot+=(now==-1);
		}
//	cout<<tot<<'\n';
	return (tot==K&&is0==true);
}

const int N_1=50;
const int K_1=2e3;
const int N_2=600;//I guess O(sqrt K) is enough.
bitset<K_1+10> f[N_2+10][N_1+5][2];//2000*2000*50?

int ans[N_2+10];
bitset<K_1+10> now;
void sol(int x,int y,int z,int pos){//f[x][y][pos]
//	cout<<"debug:len="<<x<<' '<<y<<" "<<z<<" "<<pos<<'\n';
//	cout<<"debug_sol:"<<f[x][y][z][pos]<<'\n';
	if(x==0) return;
	for(int i=x-1;i<=x-1;i++)
		for(int j=0;j<=n;j++)
			for(int k=0;k<2;k++){
				if(x==i+1&&y==min(j+1,n)&&(z==(k|(j+1==n)))){
					now.reset();
					now=(f[i][j][k]<<min(j+1,n-1));
					if(now[pos]){
						ans[i+1]=0;
						sol(i,j,k,pos-min(j+1,n-1));
						return;
					}
				}
				if(x==i+1&&y==0&&z==k){
					if(f[i][j][k][pos]){
						ans[i+1]=1;
						sol(i,j,k,pos);
						return;
					}
				}
			}
}
/* =2000*2000*50/w. */
/*
for 00000:
0101010101010100000
*/

const int N_3=200;//I guess O(sqrt K) is enough.
//const int K_1=2e3;
bitset<K_1+10> F[N_3+10][N_3+5][2];//2000*2000*50?

void sol_2(int x,int y,int z,int pos){//f[x][y][pos]
//	cout<<"debug:len="<<x<<' '<<y<<" "<<z<<" "<<pos<<'\n';
//	cout<<"debug_sol:"<<F[x][y][z][pos]<<'\n';
	if(x==0) return;
	for(int i=x-1;i<=x-1;i++)
		for(int j=0;j<=n;j++)
			for(int k=0;k<2;k++){
				if(x==i+1&&y==j+1&&(z==(k|(j+1==n)))){
					now.reset();
					int len_now=(j+1<n?i+1:n-1);
					now=(F[i][j][k]<<len_now);
					if(now[pos]){
						ans[i+1]=1;
						sol_2(i,j,k,pos-len_now);
						return;
					}
				}
				if(x==i+1&&y==0&&z==k&&pos>=(i+1)){
					if(F[i][j][k][pos-(i+1)]){
						ans[i+1]=0;
						sol_2(i,j,k,pos-(i+1));
						return;
					}
				}
			}
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
//	cout<<1<<'\n';
	cin>>subtask>>T;
	while(T--){
		cin>>n>>K;
		for(int i=1;i<=n;i++){
			char c_2;
			cin>>c_2;
			a[i]=c_2-'0';
		} 
		if(1<=subtask&&subtask<=3){//1-3.
			bool isans=false;
			for(int len=n;len<=15;len++){
				for(int i=0;i<(1<<len);i++){
					n_2=len;
					for(int j=1;j<=n_2;j++) b[j]=((i>>j-1)&1);
					if(check()){
						isans=true;
						for(int j=1;j<=n_2;j++) cout<<b[j];
						cout<<'\n';
						break;
					}
				}
				if(isans) break;
			}
			if(!isans) cout<<"Impossible\n";
		}
		else if(4<=subtask&&subtask<=6){//c_i=0.
			if(n*(n+1)/2-1>K){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=0;i<=N_2;i++)
				for(int j=0;j<=n;j++)
					f[i][j][0].reset(),f[i][j][1].reset();
			f[0][0][0][0]=1;
			bool isans=false;
			int len=0;
			for(int i=0;i<N_2;i++){
				for(int j=0;j<=n;j++){
					if(f[i][j][1][K]){
						len=i;
						sol(i,j,1,K);
						isans=true;
						break;
					}
					for(int k=0;k<2;k++){
						f[i+1][min(j+1,n)][k|(j+1==n)]|=(f[i][j][k]<<min(j+1,n-1));//add a 0.
//						f[i+1][min(j+1,N_1)][k|(j+1==N_1)]|=nxt(f[i][j][k],min(j+1,N_1-1));
						f[i+1][0][k]|=f[i][j][k];//add a 1.
					}
				}
				if(isans) break;
			}
			
			for(int i=1;i<=len;i++) cout<<ans[i];
			cout<<'\n';
		}
		else if(7<=subtask&&subtask<=9){//c_i=1.
			for(int i=0;i<=N_3;i++)
				for(int j=0;j<=N_3;j++)
					F[i][j][0].reset(),F[i][j][1].reset();
			F[0][0][0][0]=1;
			bool isans=false;
			int len=0;
			for(int i=0;i<N_3;i++){
				for(int j=0;j<N_3;j++){
					if(F[i][j][1][K]){
						len=i;
						sol_2(i,j,1,K);
						isans=true;
						break;
					}
					for(int k=0;k<2;k++){
						int len_now=(j+1<n?i+1:n-1);
						F[i+1][j+1][k|(j+1==n)]|=(F[i][j][k]<<len_now);//add a 1.
						F[i+1][0][k]|=(F[i][j][k]<<i+1);//add a 0 in the first place.
					}
				}
				if(isans) break;
			}
			
			if(!isans) cout<<"Impossible\n";
			else{
				reverse(ans+1,ans+len+1); 
				for(int i=1;i<=len;i++) cout<<ans[i];
				cout<<'\n';
				
//				cout<<"debug_check:";
//				n_2=len;
//				for(int i=1;i<=len;i++) b[i]=ans[i];
//				cout<<check()<<'\n';
			}
		}
		else cout<<"Impossible\n";//emmm.
	}
	return 0;
} 
/*
T_A [8:36,9:02]
W_init [9:02,9:07]
emmm 9s<->0.1s

T_B+C [10:40,10:56]
W_B_15 [,11:12]
C_15 [,11:20]
T_B_30/45 [,11:31](give up D,only 15),
W_B_15(B) [11:31,11:58]
check DP first... 
C_B [,12:36]
finally len=right.
but output is not right...
13:20 give up subtask 3.

fc string.out string1.ans
*/