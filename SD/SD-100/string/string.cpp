#include<bits/stdc++.h>
using namespace std;

namespace smilemask{

	#define rd read()

	inline int read(){
		int num=0,sign=1;char ch=getchar();
		while(!isdigit(ch)){
			if(ch=='-')
				sign=-1;
			ch=getchar();
		}
		while(isdigit(ch)){
			num=(num<<1)+(num<<3)+ch-'0';
			ch=getchar();
		}
		return num*sign;
	}

	void Main(){
			
	}
}

signed main(){
	int T=1;
	while(T--) smilemask::Main();
	return 0;
}


