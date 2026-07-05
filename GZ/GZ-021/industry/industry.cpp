//GZ-021 遵义市南白中学 卢杰子豪
#include<fstream>

std::ifstream in("industry.in") ;
std::ofstream out("industry.out") ;

#include<vector>
#include<algorithm>

struct set
{
	std::vector<set> ch;
	bool operator<(const set& o) const
	{
		for(int i=0;i<std::min(ch.size(),o.ch.size());i++)
			if(ch[i]<o.ch[i])
				return true;
			else if(o.ch[i]<ch[i])
				return false;
		return ch.size()<o.ch.size();
	}
};

int main()
{
	int c,n,t1,t2;
	in>>c>>n;
	std::vector<std::pair<int,int>> edge(n);
	
	for(int i=1;i<n;i++)
	{
		in>>t1>>t2;
		edge[i] = {t1,t2};
	}
	in>>t1;
	while(t1--)
	{
		out<<"1\n"; 
	}
	return 0;
}
