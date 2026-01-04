#include <iostream>
#include <future>
#include <thread>


static int function(int value) {

	return value * value;
}

template<typename T, typename Func>
void async_for_each(T first, T last, Func f) {
	const int len = std::distance(first, last);
	if (!len)
		return;

	if (len < 5)
	{
		std::for_each(first, last, f);
	}
	else {
		T const midl = first + len / 2;

		std::future<void> first_part = std::async(&async_for_each<T, Func>, first, midl, f);
		std::this_thread::sleep_for(std::chrono::milliseconds(3)); // эта пауза дает правильную очередность
		std::future<void> last_part = std::async(&async_for_each<T, Func>, midl, last, f);
		first_part.get();
		last_part.get();
	}
}
static void printVector(std::vector<int>& l) {
	for (const auto& elem : l)
		std::cout << elem << " ";
	std::cout << std::endl;
}
int main()
{

	std::vector<int> v{ 1,2,3,4,5,6,7,8,9,10 };
	printVector(v);
	async_for_each(v.begin(), v.end(), [](int value) {std::cout << function(value) << " "; });

}