#include <iostream>

int main(int argc, const char* argv[])
{

	int i = 1; // 4Byte 2**31
	unsigned int ui = 1; // 4Byte 2*32

	short s = 1; // 2Byte 2**15
	unsigned short us = 1; // 2Byte 2**16

	long l = 1; // 4Byte 2**31
	unsigned long ul = 1; // 4Byte 2**32

	char c = 75; //K 1Byte 

	float f = 1.0f;
	double d = 1.0;
	long double ld = 1.0;

	bool b = true; // 1Byte wasted!!!

	// 上面这些只用来演示各类型所占字节数，不参与后续计算；
	// 显式 (void) 掉，避免 /W3 下的“未使用变量”警告淹没真正的报错。
	(void)i; (void)ui; (void)s; (void)us;
	(void)l; (void)ul; (void)c; (void)f;
	(void)d; (void)ld; (void)b;

	// 均为真
	// 独立作用域：块内的 a/b/c/d 是局部变量，允许与外层同名（遮蔽），
	// 不再触发“同一作用域重复定义”。
	// 非 0 的数值（含负数）转 bool 一律为 true。
	{
		bool a = true;
		bool b = 1;
		bool c = 2;
		bool d = -1;
		std::cout << "均为真: " << a << " " << b << " " << c << " " << d << std::endl;
	}

	//均为假
	// 0、NULL、空指针转 bool 一律为 false。
	{
		bool e = false;
		bool f = 0;
		bool g = NULL;
		void* ptr = nullptr;
		bool h = ptr;
		std::cout << "均为假: " << e << " " << f << " " << g << " " << h << std::endl;
	}

	return 0;
}