#include<bits/stdc++.h>
using namespace std;
int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<48||ch>57){
		if(ch=='-'){
			f=-f;
		}
		ch=getchar();
	}
	while(ch>=48&&ch<=57){
		x=x*10+ch-48;
		ch=getchar();
	}
	return x*f;
}
int s1[251];
int s2[251];
deque<int>q;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int a,b,c,d,e,f;
	a=read();
	b=read();
	while(b--){
		c=read();
		d=read();
		e=0;
		for(int v=1;v<=c;++v){
			s1[v]=read();
		}
		for(int v=1;v<=d;++v){
			s2[v]=read();
		}
		for(int v=1;v<=c;++v){
			e=e^s1[v];
		}
		for(int v=1;v<=d;++v){
			e=e^s2[v];
		}
		if(e){
			puts("No");
			continue;
		}
		if(d==1){
			for(int v=1;v<=c;++v){
				e=e^s1[v];
			}
			if(e==s2[1]){
				puts("Yes");
				for(int v=1;v<c;++v){
					putchar('1');
					putchar(' ');
				}
				putchar('\n');
			}
			else{
				puts("No");
			}
			continue;
		}
		if(c==d){
			e=0;
			for(int v=1;v<=c;++v){
				if(s1[v]!=s2[v]){
					e=1;
					break;
				}
			}
			if(!e){
				puts("Yes");
				putchar('\n');
			}
			else{
				puts("No");
			}
			continue;
		}
		if(c<=16){
			e=0;
			for(int v=0;v<(1<<c-d);++v){
				for(int var=1;var<=c;++var)q.push_back(s1[var]);
				for(int var=0;var<c-d;++var){
					if(v&(1<<var)){
						f=q.back();
						q.pop_back();
						f=f^q.back();
						q.pop_back();
						q.push_front(f);
					}
					else{
						f=q.front();
						q.pop_front();
						f=f^q.front();
						q.pop_front();
						q.push_back(f);
					}
				}
				e=1;
				for(int var=1;var<=d;++var){
					if(s2[var]!=q.front()){
						e=0;
					}
					q.pop_front();
				}
				if(e){
					puts("Yes");
					for(int var=0;var<c-d;++var){
						cout<<(v>>var&1)+1;
						putchar(' ');
					}
					putchar('\n');
					break;
				}
			}
			if(!e)puts("No");
			continue;
		}
		puts("Yes");
		for(int var=0;var<c-d;++var){
			putchar('1');
			putchar(' ');
		}
		putchar('\n');
	}
	return 0;
} 