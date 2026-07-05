#include <bits/stdc++.h>
using namespace std;
string s ;
long long c , t , n , k , flag , l , f0 , al ;
bool cnt(string a , string b){
	long long x  = a.size() , y = b.size() , l = min(x,y);
	for(long long i = 0  ; i < l ; i++){
		if(a[i]<b[i]){
			return 1 ;
		}else if(a[i]>b[i]){
			return 0 ;
		}
	}
	return x<y ;
}
long long dfs(string a , long long x){
	if(flag==0)return 0 ;
	if(x==0){
		long long m = 0 ;string son ;
		long long ln = a.size() ;
		for(long long i = 1 ; i <= ln ; i++){
			for(long long l = 1 ; l <= ln-i+1 ; l++){
				son = "" ;
				for(long long o = l-1 ; o <= l+i-2 ; o++){
					son = son+a[o] ;
				}
				m+=cnt(son,s) ;
			}
		}
		if(m>k)return 2 ;
		if(m==k){
			cout << a << endl ;
			return 0 ;
		}
		return 1 ;
	}else{
		flag = min(flag,dfs('0'+a,x-1)) ;
		flag = min(flag,dfs('1'+a,x-1)) ;
		flag = min(flag,dfs(a+'1',x-1)) ;
		flag = min(flag,dfs(a+'0',x-1)) ;
		return flag ;
	}
}
int main(){
	freopen("string.in","r",stdin) ;
	freopen("string.out","w",stdout) ;
	cin >> c >> t ;
	for(long long i = 1 ; i <= t ; i++){
		cin >> n >> k ;
		cin >> s ;
		flag = 3 ;
		l = s.size() ;
		if(s=="0"){
			cout << "Impossible" << endl ;
			continue ;
		}
		f0 = 1 ;
		for(long long j = 0 ; j < l ; j++){
			if(s[j]=='1'){
				f0 = 0 ;
				break ;
			}
		}
		for(long long j = 0 ;; j++){
			if(j==0)al = 0 ;
			else al = 1 ;
			long long tl = dfs(s,j) ;
			if(tl==2){
				cout << "Impossible" << endl ;
				break ;
			}else if(tl==0){
				break ;
			}
		}
	}
	return 0 ;
}
