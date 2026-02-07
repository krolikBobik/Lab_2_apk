#include <Windows.h>
#include <time.h>
//#include <ctime>
#include <iostream>
#define REP 1000000

using namespace std;

int main()
{
	//const short QuantityA = 2;
	const short QuantityE = 256;
	short array1[QuantityE];
	short array2[QuantityE];
	short arrayAve[QuantityE];
	clock_t start, end;
	int sum = 0, count = 0;

//	LARGE_INTEGER freq, t1, t2;
//	QueryPerformanceFrequency(&freq);


	// С
	start = clock();
	//QueryPerformanceCounter(&t1);

	for (int rep = 0; rep < REP; rep++)
	{
		sum = 0;
			for (int i = 0; i < QuantityE; i++) 
			{
				array1[i] = i * 2;
				array2[i] = i;
				arrayAve[i] = (array1[i] + array2[i]) / 2;
				sum += arrayAve[i];
			}
	}

	end = clock();
	cout << "C: \n\ttime = " << (end-start) << " ms\n\tsum = " << sum << "\n\n";
	//QueryPerformanceCounter(&t2);
	//cout << "C: t = " << (t2.QuadPart - t1.QuadPart) << "\tsum = " << sum << endl;

	// Asm imul si , two
	start = clock();
	//QueryPerformanceCounter(&t1);
	short two = 2;

	_asm pusha;
	for (int rep = 0; rep < REP; rep++)
	{
		sum = 0;
		_asm 
		{	
			xor esi, esi
			xor eax, eax
		Met:
			mov ax, si;
			imul ax , two

			mov array1[2 * esi], ax
			mov array2[2 * esi], si

			mov ax, array1[2 * esi]
			add ax, array2[2 * esi]
			sar ax, 1					// пиздатое деление на 2 (из айловта)
			mov arrayAve[2 * esi], ax

			add sum, eax
			inc esi
			cmp si, QuantityE
		jne Met

			xor esi, esi
		}
	}
	_asm popa;

	end = clock();
	cout << "ASM: \n\ttime = " << (end-start) << " ms\n\tsum = " << sum << "\n\n";
	//QueryPerformanceCounter(&t2);
	//cout << "ASM: t = " << (t2.QuadPart - t1.QuadPart) << "\tsum = " << sum << endl;

	//3) MMX
	short X[4];
	start = clock();
	//QueryPerformanceCounter(&t1);
	_asm pusha;

	for (int rep = 0; rep < REP; rep++)
	{
		sum = 0;
		//short i = 0;	// я вообще хз что тут происходит
		
			_asm
			{
				xor esi , esi
				pxor mm7 , mm7
				pxor mm1 , mm1
				pxor mm2 , mm2
			metka1:
				mov ax , si
				imul ax , two

				mov array1[2 * esi], ax
				mov array2[2 * esi], si
				inc si
				cmp si , QuantityE
			jne metka1;
			
				xor esi, esi
			loop1:		
				movq mm0 , array1[esi]
				movq mm1 , array2[esi]
				pavgw mm0 , mm1
				movq arrayAve[esi] , mm0
				paddw mm7 , mm0
				add esi , 8

				mov ax , QuantityE
				imul ax , 2
				cmp esi, eax
			jne loop1
				movq X , mm7
				emms
			}
		
		for (int j = 0; j < 4; j++)
		{
			sum += X[j];
			X[j] = 0;
		}
	}
	_asm popa;

	end = clock();
	//QueryPerformanceCounter(&t2);
	//cout << "MMX: t = " << (t2.QuadPart - t1.QuadPart) << "\tsum = " << sum << endl;
	cout << "ASM MMX: \n\ttime = " << (end-start) << " ms\n\tsum = " << sum << "\n\n";

	system("pause");
	return 0;
}
















//#include <Windows.h>
//#include <time.h>
//#include <ctime>
//#include <iostream>
//#define REP 1000000
//
//using namespace std;
//
//int main()
//{
//	const short QuantityA = 2;	//кол матриц
//	const short QuantityE = 256;	// кол элементов в матрице
//	short array1[QuantityE];
//	short array2[QuantityE];
//	short arrayAve[QuantityE];
//	clock_t start, end;
//	int sum = 0, count = 0;				// сумма и подсчёт
//
//	cout << "Count iteration: " << QuantityA << " x " << QuantityE << " = " << QuantityA * QuantityE << endl;
//
//	// С
//	start = clock();
//
//	for (int rep = 0; rep < REP; rep++)
//	{
//		sum = 0;
//		for (int i = 0; i < QuantityA; i++) 
//		{
//			for (int j = 0; j < QuantityE; j++) 
//			{
//				array1[j] = i;
//				array2[j] = j;
//				arrayAve[j] = (array1[j] + array2[j]) / 2;
//				sum += arrayAve[j];
//			}
//		}
//	}
//
//	end = clock();
//	cout << "C: \ttime = " << (end-start) << " ms\n\tsum = " << sum << "\n\n";
//
//	// Asm imul si , two
//	start = clock();
//
//	_asm pusha;
//	for (int rep = 0; rep < REP; rep++)
//	{
//		sum = 0;
//		for (short i = 0; i < QuantityA; i++)
//		{
//			_asm 
//			{	
//				xor esi, esi;
//			Met:
//				mov ax, i;
//				mov array1[2 * esi], ax;
//				mov array2[2 * esi], si;
//
//				mov ax, array1[2 * esi];
//				add ax, array2[2 * esi];
//				sar ax, 1;					// пиздатое деление на 2 (из айловта)
//				mov arrayAve[2 * esi], ax;
//
//				add sum, eax;
//				inc esi;
//				cmp si, QuantityE;
//			jne Met;
//
//				xor esi, esi;
//			}
//		}
//	}
//	_asm popa;
//
//	end = clock();
//	cout << "ASM: \ttime = " << (end-start) << " ms\n\tsum = " << sum << "\n\n";
//
//
//	LARGE_INTEGER freq, t1, t2;
//	QueryPerformanceFrequency(&freq);
//	QueryPerformanceCounter(&t1);
//
//
/////	3) MMX
//	//sum = 0;
//	//short X[4];
//	//QueryPerformanceCounter(&t1);
//	//_asm pusha;
//	//for (short i = 0; i < QuantityA; i++) {
//	//	_asm {
//	//		xor esi, esi;
//	//	metka1:
//	//		mov ax, i;
//	//		mov array1[2 * esi], ax;
//	//		mov array2[2 * esi], si;
//	//		inc si;
//	//		cmp si, QuantityE;
//	//	jne metka1;
//	//		
//	//		mov cx, QuantityE;
//	//		sar cx, 2;
//	//		xor esi, esi;
//	//	loop1:
//	//		movq mm0, array1[8 * esi];
//	//		paddw mm0, array2[8 * esi];
//	//		psraw mm0, 1;
//	//		movq arrayAve[8 * esi], mm0;
//	//		paddw mm7, mm0;
//	//		inc esi;
//	//	loop loop1;
//	//		movq X, mm7;
//	//		
//	//		emms;
//	//	}
//	//}
//	//_asm popa;
//	//for (int i = 0; i < 4; i++) {
//	//	sum += X[i];
//	//}
//	//QueryPerformanceCounter(&t2);
//	//cout << "MMX: t = " << (t2.QuadPart - t1.QuadPart) << "\tsum = " << sum << endl;
//	system("pause");
//}