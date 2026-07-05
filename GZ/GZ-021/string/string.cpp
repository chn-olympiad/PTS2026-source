//GZ-021 遵义市南白中学 卢杰子豪 

#include<fstream>
#include<array>
#include<cmath>

std::ofstream out("string.out");
std::ifstream in("string.in");

constexpr std::size_t max_size{2000};
std::array<std::size_t,max_size> cnt;
std::array<char,max_size> str;
auto output(std::size_t l,std::size_t r) -> void
{
	while(l<=r)
		out<<str[l++];
	out<<'\n';
}
auto dfs_front(std::size_t beg,std::size_t front,std::size_t end,std::size_t total,int k) -> std::size_t
{
	--beg;
	str[beg]='0';
	auto old{total};
	if(str[beg]==str[front])
		cnt[beg]=cnt[beg+1];
	else
		cnt[beg]=end-beg+1;
	if((total+=cnt[beg])>k);
	else if(total==k)
		return beg;
	else
		return dfs_front(beg,front,end,total,k);
	str[beg]='1';
	total=old;
	if(str[beg]==str[front])
		cnt[beg]=cnt[beg+1];
	else
		cnt[beg]=0;
	if((total+=cnt[beg])>k)
		return 0;
	else if(total==k)
		return beg;
	else
		return dfs_front(beg,front,end,total,k);
}
int main()
{
	int c,t,n,k;
	in>>c>>t;
	while(t--)
	{
		in>>n>>k;
		const auto beg{(max_size-n)>>1};
		const auto end{beg+n-1};
		for(auto offset{beg};offset<=end;offset++)
			in>>str[offset];
		cnt[end] = str[end]<str[beg] || (end!=beg&&str[end]==str[beg]);
		auto total{cnt[end]};
		for(auto offset{end-1};offset>=beg;offset--)
		{
			if(str[offset]==str[beg])
				cnt[offset] = cnt[offset+1] + 1;
			else if(str[offset]>str[beg])
				cnt[offset] = 0;
			else
				cnt[offset] = end-offset+1;

			total+=cnt[offset];
		}
		cnt[beg]--;
		total--;
		if(total == k)
			output(beg,end);
		else if(total > k||(!total&&str[beg]=='0'))
			out<<"Impossible\n";
		else
		{
			//special
			if(c>=4&&c<=6)//all zero
			{
				auto en{end};
				auto last{end-beg};
				while(total<k)
				{
					++en;
					if(total+last<=k)
					{
						total+=last;
						str[en]='0';
						if(last<end-beg)
							++last;
					}
					else
					{
						str[en]='1';
						last=1;
					}
				}
				output(beg,en);
				continue;
			}

			if(c>=7&&c<=9)//all one
			{
				if(k-total<end-beg)
				{
					out<<"Impossible\n";
					continue;
				}
				auto bg{beg};
				auto en{end};
				auto last{end-beg+2};
				while(total<k)
				{
					--bg;
					str[bg]='0';
					total+=last;
					last++;
				}
				while(total>k&&bg!=beg)
				{
					++bg;
					++en;
					str[en]='0';
					total--;
				}
				if(total>k)
				{
					if(total-en-end==k)
						str[end+1]='1';
					else
					{
						auto offset{en-(end-beg)-(total-k-1)};
						auto cunt{0};
						while(str[offset]=='1')
							++offset,++cunt;
						for(auto count{beg};count<=end+cunt;count++,offset++)
							str[offset] = '1',en=std::max(en,offset);
					}
				}
				output(bg,en);
				continue;
			}

			//try exfront
			if(auto front=dfs_front(beg,beg,end,total,k))
				output(front,end);
			else
				out<<"Impossible\n";

			//try exend

			//try both?

		}
	}
	return 0;
}
