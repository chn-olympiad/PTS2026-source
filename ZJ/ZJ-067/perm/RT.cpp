//#define zjh ""
#define SC "SC"
#define TC "TC"
#include<bits/stdc++.h>
using namespace std;
constexpr int Cas(20),TL(1000);

bool ans;
char opt[100];
double B,E;

signed main() {
#ifdef zjh
	const vector<int> Sam {1};
#else
	vector<int> Sam(Cas,0);
	iota(Sam.begin(),Sam.end(),1);
#endif // zjh
	for(const int &cas:Sam) {
		cerr<<'#'<<cas<<':'<<endl;
#ifdef zjh
		sprintf(opt,"./" SC " < " zjh "%d.in > " zjh "%d.out",cas,cas);
		B=clock(),ans=system(opt),E=clock(),cerr<<"T:"<<fabs(B-E)<<endl;
#else
		system("./DG > In.txt");
		ans=system("./" SC " < In.txt > Out.txt");
		cerr<<ans<<endl;
#endif // zjh
		if(ans) {
			cerr<<"WA"<<endl;
			break;
		}
		if(fabs(B-E)>TL) {
			cerr<<"TLE"<<endl;
			break;
		}
		cerr<<"AC"<<endl;
	}
	return 0;
}