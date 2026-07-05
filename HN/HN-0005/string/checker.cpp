#include<bits/stdc++.h>
using namespace std;

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BOLD    "\033[1m"

int tc,T,n,k,cnt;
bool fl;

int main([[maybe_unused]] int argc, char* argv[]) {
    ifstream fin(argv[1]);
    ifstream fout(argv[2]);
    ifstream fans(argv[3]);
	fin>>tc>>T;
	while(T--){
		string s1,s2,s3;
		fin>>n>>k>>s1,fout>>s2,fans>>s3,cnt=fl=0;
		if(s3=="Impossible"){
			if(s2!="Impossible")
				return cout<<BOLD<<RED<<"Wrong Answer 1"<<endl,0;
			continue;
		}
		if(s2.size()!=s3.size())
			return cout<<BOLD<<RED<<"Wrong Answer 2"<<endl,0;
		string tmp;
		for(int i=0;i<(int)s2.size();tmp.clear(),i++)
			for(int j=i;j<(int)s2.size();j++)
				tmp+=s2[j],cnt+=(tmp<s1),fl|=(tmp==s1);
		if(cnt!=k)
			return cout<<BOLD<<RED<<"Wrong Answer 3"<<endl,0;
		if(!fl)
			return cout<<BOLD<<RED<<"Wrong Answer 4"<<endl,0;
	}
	cout<<BOLD<<GREEN<<"Accepted"<<endl;
	return 0;
}