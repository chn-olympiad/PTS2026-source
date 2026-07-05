#include"perm.h"
#include<iostream>
#include<random>
#include<vector>
#include<set>
using namespace std;
int tc,fw0;
vector<int> d;
set<int> fdw;
mt19937 rnd(125640);
void init(int c, int t){
	tc=c;
    return;
}
vector<int> perm(int n){
	d.resize(n);
	fw0=-1;
	if(tc!=9 && tc!=10){
		for(int i=1<<14;i;i>>=1){
			fw0+=i;
			if(fw0>=n-1 || query(0,fw0))
				fw0-=i;
		}
	}
	fw0++;
	d[fw0]=0;
	int kl=fw0,kr=fw0,ll=fw0,lr=fw0,z=1;
	while(kl>0 || kr<n-1){
		kl--;
		if(kl<0)
			kl++;
		kr++;
		if(kr>=n)
			kr--;
		int fz1=query(kl,kr),fz2,fx;
		if(fz1==z)
			continue;
		if(ll==kl){
			fz2=fz1;
			fx=1;
		}
		else if(lr==kr){
			fz2=fz1;
			fx=0;
		}
		else{
			if(rnd()&1){
				fz2=query(ll,kr);
				if(fz2!=z)
					fx=1;
				else{
					fz2=query(kl,lr);
					fx=0;
				}
			}
			else{
				fz2=query(kl,lr);
				if(fz2!=z)
					fx=0;
				else{
					fz2=query(ll,kr);
					fx=1;
				}
			}
		}
		if(fx){
			for(int i=lr+1;i<=kr;i++)
				fdw.insert(i);
			while(z<fz2){
				d[*fdw.rbegin()]=z++;
				fdw.erase(prev(fdw.end()));
			}
			if(z==fz1)
				kl=ll;
			else{
				int fkl=kl;
				for(kl=ll-1;kl>=0;kl--){
					fdw.insert(kl);
					int fz3=(kl!=fkl)?query(kl,kr):fz1;
					while(z<fz3){
						d[*fdw.begin()]=z++;
						fdw.erase(fdw.begin());
					}
					if(z==fz1)
						break;
				}
			}
		}
		else{
			for(int i=ll-1;i>=kl;i--)
				fdw.insert(i);
			while(z<fz2){
				d[*fdw.begin()]=z++;
				fdw.erase(fdw.begin());
			}
			if(z==fz1)
				kr=lr;
			else{
				int fkr=kr;
				for(kr=lr+1;z!=fz1 && kr<n;kr++){
					fdw.insert(kr);
					int fz3=(kr!=fkr)?query(kl,kr):fz1;
					while(z<fz3){
						d[*fdw.rbegin()]=z++;
						fdw.erase(prev(fdw.end()));
					}
					if(z==fz1)
						break;
				}
			}
		}
		ll=kl;
		lr=kr;
	}
    return d;
}
