#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int c,t;
void init(int nc,int nt){
	c=nc;t=nt;
}
vector<int> perm(int n){
//	froepen("pern.in","r",stdout)
//	feropen("pern.out",'w',stdin);
//  cin>>c>>t;
//  cin>>n>>a[i];
	vector<int> ans(n);
	int l=0,r=0,k=1;
	for(int i=0;i<n;i++){
		int now=query(i,i);
		if(now){
			ans[i]=1;
			l=r=i;
			break;
		}
	}
//	srand(time(0));
//	srand(rand());
//	srand(rand());
//	srand(rand());
//	srand(rand());
	while(k<n){
//		cout<<l<<' '<<r<<endl;
//		for(auto i:ans) cout<<i<<' ';
//		cout<<endl;
//		int where=rand()%2;
		int where=0;
//		cout<<where<<endl;
		if(where){		
			bool fg=0;
//			for(int nl=l-1;nl>=0;nl--){
//				int now=query(nl,r);
//				if(now>k){
//					fg=1;
//					for(int nw=k,ni=nl;nw<now;nw++,ni++){
//						while(ans[ni]) ni++;
//						ans[ni]=nw+1;
//					}
//					k=now;
//					l=nl;
//					break;
//				}
//			}
			int nnl=0,nnr=l-1,now=-1,noww=0;
			while(nnl<=nnr){
				int md=(nnl+nnr)>>1;
//				cout<<"md r "<<md<<' '<<r<<endl;
				int nw=query(md,r);
				if(nw>k){
					nnl=md+1;
					now=md;
					noww=nw;
				}else{
					nnr=md-1;
				}
			} 
			if(now!=-1){
				fg=1;
				for(int nw=k,ni=now;nw<noww;nw++,ni++){
					while(ans[ni]) ni++;
					ans[ni]=nw+1;
				}
				k=noww;
				l=now;
			}
			if(!fg){
				nnl=r+1,nnr=n-1,now=-1,noww=0;
				while(nnl<=nnr){
					int md=(nnl+nnr)>>1;
//					cout<<"l md "<<l<<' '<<md<<endl;
					int nw=query(l,md);
					if(nw>k){
						nnr=md-1;
						now=md;
						noww=nw;
					}else{
						nnl=md+1;
					}
				} 
				if(now!=-1){
					fg=1;
					for(int nw=k,ni=now;nw<noww;nw++,ni--){
						while(ans[ni]) ni--;
						ans[ni]=nw+1;
					}
					k=noww;
					r=now;
				}
			}
		}else{			
			bool fg=0;
//			for(int nl=l-1;nl>=0;nl--){
//				int now=query(nl,r);
//				if(now>k){
//					fg=1;
//					for(int nw=k,ni=nl;nw<now;nw++,ni++){
//						while(ans[ni]) ni++;
//						ans[ni]=nw+1;
//					}
//					k=now;
//					l=nl;
//					break;
//				}
//			}
			int nnl=r+1,nnr=n-1,now=-1,noww=0;
			while(nnl<=nnr){
				int md=(nnl+nnr)>>1;
//				cout<<"l md "<<l<<' '<<md<<endl;
				int nw=query(l,md);
				if(nw>k){
					nnr=md-1;
					now=md;
					noww=nw;
				}else{
					nnl=md+1;
				}
			} 
			if(now!=-1){
				fg=1;
				for(int nw=k,ni=now;nw<noww;nw++,ni--){
					while(ans[ni]) ni--;
					ans[ni]=nw+1;
				}
				k=noww;
				r=now;
			}
			if(!fg){
				nnl=0,nnr=l-1,now=-1,noww=0;
				while(nnl<=nnr){
					int md=(nnl+nnr)>>1;
//					cout<<"md r "<<md<<' '<<r<<endl;
					int nw=query(md,r);
					if(nw>k){
						nnl=md+1;
						now=md;
						noww=nw;
					}else{
						nnr=md-1;
					}
				} 
				if(now!=-1){
					fg=1;
					for(int nw=k,ni=now;nw<noww;nw++,ni++){
						while(ans[ni]) ni++;
						ans[ni]=nw+1;
					}
					k=noww;
					l=now;
				}
			}
		}
	}
	for(auto &i:ans) i-=1;
	return ans;
}
/*
--------
- 文件名: D:\999999-9999999\perm\perm.cpp
- 编译器名: WinLibs GCC 13.2.0 C++14 O2

处理 C++ 源文件...
--------
- C++ 编译器: C:\winlibs-gcc\bin\g++.exe
- 命令: g++.exe "D:\999999-9999999\perm\perm.cpp" -o "D:\999999-9999999\perm\perm.exe" -O2 -Wall g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static -I"C:\winlibs-gcc\include" -I"C:\winlibs-gcc\x86_64-w64-mingw32\include" -I"C:\winlibs-gcc\lib\gcc\x86_64-w64-mingw32\13.2.0\include" -L"C:\winlibs-gcc\lib" -L"C:\winlibs-gcc\x86_64-w64-mingw32\lib" -Wl,--stack=2147483647
C:/winlibs-gcc/bin/../lib/gcc/x86_64-w64-mingw32/13.2.0/../../../../x86_64-w64-mingw32/bin/ld.exe: cannot find g++: No such file or directory

C:/winlibs-gcc/bin/../lib/gcc/x86_64-w64-mingw32/13.2.0/../../../../x86_64-w64-mingw32/bin/ld.exe: C:\Users\Administrator\AppData\Local\Temp\ccSlbSDO.o:perm.cpp:(.text+0x0): multiple definition of `init(int, int)'; C:\Users\Administrator\AppData\Local\Temp\ccXvL19Q.o:perm.cpp:(.text+0x0): first defined here
C:/winlibs-gcc/bin/../lib/gcc/x86_64-w64-mingw32/13.2.0/../../../../x86_64-w64-mingw32/bin/ld.exe: C:\Users\Administrator\AppData\Local\Temp\ccSlbSDO.o:perm.cpp:(.text+0x10): multiple definition of `perm(int)'; C:\Users\Administrator\AppData\Local\Temp\ccXvL19Q.o:perm.cpp:(.text+0x10): first defined here
C:/winlibs-gcc/bin/../lib/gcc/x86_64-w64-mingw32/13.2.0/../../../../x86_64-w64-mingw32/bin/ld.exe: C:\Users\Administrator\AppData\Local\Temp\ccSlbSDO.o:perm.cpp:(.bss+0x4): multiple definition of `c'; C:\Users\Administrator\AppData\Local\Temp\ccXvL19Q.o:perm.cpp:(.bss+0x4): first defined here
C:/winlibs-gcc/bin/../lib/gcc/x86_64-w64-mingw32/13.2.0/../../../../x86_64-w64-mingw32/bin/ld.exe: C:\Users\Administrator\AppData\Local\Temp\ccSlbSDO.o:perm.cpp:(.bss+0x0): multiple definition of `t'; C:\Users\Administrator\AppData\Local\Temp\ccXvL19Q.o:perm.cpp:(.bss+0x0): first defined here

collect2.exe: error: ld returned 1 exit status

编译结果...
--------
- 错误: 1
- 警告: 0
- 编译时间: 3.27s
CCF官方编译选项:grader.cpp -o perm -std=gnu++14 -O2 -static 
*/ 
