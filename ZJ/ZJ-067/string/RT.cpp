#define zjh "string"
#define SC "SC"
#define TC "TC"
#include<bits/stdc++.h>
using namespace std;
constexpr int Cas(20),TL(1000);

char opt[100];
double B,E;

signed main() {
#ifdef zjh
	const vector<int> Sam {2};
#else
	vector<int> Sam(Cas,0);
	iota(Sam.begin(),Sam.end(),1);
#endif // zjh
	for(const int &cas:Sam) {
		cerr<<'#'<<cas<<':'<<endl;
#ifdef zjh
		sprintf(opt,"./" SC " < " zjh "%d.in > " zjh "%d.out",cas,cas);
		B=clock(),system(opt),E=clock(),cerr<<"T:"<<fabs(B-E)<<endl;
		sprintf(opt,"./CH " zjh "%d.in " zjh "%d.out " zjh "%d.ans",cas,cas,cas);
#else
		system("./DG > In.txt");
		B=clock(),system("./" TC " < In.txt > Ans.txt"),E=clock(),cerr<<"T:"<<fabs(B-E)<<endl;
		B=clock(),system("./" SC " < In.txt > Out.txt"),E=clock(),cerr<<"T:"<<fabs(B-E)<<endl;
		sprintf(opt,"./CH In.txt Out.txt Ans.txt");
#endif // zjh
		if(system(opt)) {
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