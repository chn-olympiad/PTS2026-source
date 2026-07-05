#include <bits/stdc++.h>
using namespace std;
long long n , c , t , m , a[2000] , ta[2000] , b[255] , ans ;
long long read(){
	long long x = 0 ;
	char c = getchar() ;
	while(c>'9'||c<'0'){
		c = getchar() ;
	}
	while(c>='0'&&c<='9'){
		x = x*10+c-'0' ;
		c = getchar() ;
	}
	return x ;
}
void dfs(long long x , string s ){
	if(ans)return ;
	if(x==0){
		for(long long i = 751 ; i <= 750+n;i++){
			ta[i] = a[i] ;
		}
		long long k = s.size() ;long long l = 751 , r = 750+n;
		for(long long i = 0 ; i < k ; i++){
			if(s[i]=='1'){
				r++ ;
				ta[r] = ta[l]^ta[l+1] ;
				l+=2 ;
			}else if(s[i]=='2'){
				l-- ;
				ta[l] = ta[r]^ta[r-1] ;
				r-=2 ;
			}
		}
		long long f = 0 ;
		for(long long i = l ; i <= r ; i++){
			if(ta[i]==b[i-l+1])f++ ;
		}
		if(f==m){
			ans = 1 ;
			cout << "Yes" << endl ;
			for(long long i = 0 ; i < k ; i++){
				cout << s[i] << " " ;
			}
			cout << endl ;
			return ;
		}
		return ;
	}
	dfs(x-1,s+'1') ;
	dfs(x-1,s+'2') ;
	return ;
}
int main(){
	freopen("night.in","r",stdin) ;
	freopen("night.out","w",stdout) ;
	c = read();t=read() ;
	for(long long i = 1 ; i <= t ; i++){
		n = read();m=read() ;
		long long f = 0 ;
		memset(a,-1,sizeof a) ;
		for(long long j = 751 ; j <= 750+n ; j++){
			a[j]=read() ;
		}
		for(long long j = 1 ; j <= m ; j++){
			b[j]=read() ;
			if(a[j+750]==b[j])f++ ;
		}
		if(n==m && m==f){
			cout << "Yes" << endl << endl ;
			continue ;
		}else if(n==m && m!=f){
			cout << "No" << endl ;
			continue ;
		}
		ans = 0 ;
		dfs(n-m,"") ;
		if(ans==0){
			cout << "No" << endl ;
		}
	}
	return 0 ;
}
