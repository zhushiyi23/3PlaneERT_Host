#include <windows.h>
#include <stdio.h>
#include "CyAPI.h"
#include <iostream>
#include <iomanip>
#include <queue>
#include <thread>
#include <time.h>
#include <fstream>

using namespace std;

queue<unsigned char> dataque;
float hex2dex_datap(unsigned char value[4]);
void calldatathread();
void datacal();
void stopsign();

ofstream mycout("D:/ERT_3PLANE_data.txt");//地址
//ofstream mycout1("D:/ECTdata1.txt");//地址

BOOL ReadThreadLooping = TRUE;

int	main()
{
	bool opened = false;
	int i, k = 0;

	HANDLE hDevice;
	CCyUSBDevice* USBdevice = new CCyUSBDevice(hDevice);

	int	nDeviceCount = USBdevice->DeviceCount();

	for (int nIdx = 0; nIdx < USBdevice->DeviceCount(); nIdx++)
	{
		if (USBdevice->Open(nIdx))
		{
			opened = true;
		}
		cout << USBdevice->DeviceName << endl;
		cout << hex << USBdevice->VendorID << endl;
		cout << hex << USBdevice->ProductID << endl;
	}
	CCyControlEndPoint* Ept;
	OVERLAPPED outOvLap, inOvLap;

	outOvLap.hEvent = CreateEvent(NULL, false, false, "CYUSB_OUT");
	inOvLap.hEvent = CreateEvent(NULL, false, false, "CYUSB_IN");

	UCHAR inBuf[512];
	ZeroMemory(inBuf, 512);
	UCHAR buffer[512] = { 0x02,0x11 };//第一个字节代表模态，02对应12电极，15的1代表运行帧，5代表频率500k
	LONG length = 512;
	LONG inlen = 512;
	Ept->ReqCode = 0xAB;
	cout << endl;
	bool success = 0;

	if (opened)
	{
		UCHAR* outContext = USBdevice->BulkOutEndPt->BeginDataXfer(buffer, length, &outOvLap);
		USBdevice->BulkOutEndPt->WaitForXfer(&outOvLap, 200);
		USBdevice->BulkOutEndPt->FinishDataXfer(buffer, length, &outOvLap, outContext);
		cout << "开始" << endl;
		thread calltask(calldatathread);
		//thread stoptask(stopsign);
		//calltask.detach();
		//stoptask.detach();
		while (1)
		{
			for (; ReadThreadLooping;)
			{

				Sleep(0);
				UCHAR* inContext = USBdevice->BulkInEndPt->BeginDataXfer(inBuf, inlen, &inOvLap);
				USBdevice->BulkInEndPt->WaitForXfer(&inOvLap, 100);
				success = USBdevice->BulkInEndPt->FinishDataXfer(inBuf, inlen, &inOvLap, inContext);

				if (success)
				{
					success = 0;
					for (i = 0; i < 456; i++)
					{
						dataque.push(inBuf[i]);
			
						//cout <<hex<<int( inBuf[i]) << endl;
					}
					memset(inBuf, 0, sizeof(inBuf));
				}
			}
		}
	}
	return	0;
}

float hex2dex_datap(unsigned char value[4])
{
	int bug[4];
	int i;
	int a = 0;
	for (i = 0; i < 4; i++)
	{
		bug[i] = (int)value[i];
		a = (a << 8) + bug[i];
	}
	float data = *(float*)&a;
	return data;
}

unsigned char emtsavebyte[3000];
DWORD starttime = clock();
DWORD currenttime;

void calldatathread()
{
	int i = 0;
	int cnt = 0;
	while (1)
	{
		while (dataque.empty()) { Sleep(1); continue; }
		if (dataque.front() == 0x55)
		{
			//cout << "  1  " << (int)dataque.front() << endl;
			//mycout1 << (int)dataque.front() << endl;
			dataque.pop();
			while (dataque.empty()) { Sleep(1); }
			if (dataque.front() == 0x55)
			{
				//cout << "   2  " << (int)dataque.front() << endl;
				//mycout1 << (int)dataque.front() << endl;
				dataque.pop();
				while (1)
				{
					while (dataque.empty()) { Sleep(1); }
					emtsavebyte[i] = dataque.front();
					//cout <<dec<<i<<"    " <<hex<< (int)dataque.front() << endl;
					//mycout1 << (int)dataque.front() << endl;
					dataque.pop();
					i++;
					if (i == 2880)//5281056
					{
						i = 0;
						while (dataque.empty()) { Sleep(1); }
						if (dataque.front() == 0xAA)
						{
							//cout << (int)dataque.front() << endl;
							cnt++;
							cout <<dec<< cnt<< endl;
							dataque.pop();
							datacal();
							break;
						}
						else
						{
							memset(emtsavebyte, 0, sizeof(emtsavebyte));
							break;
						}
					}
				}
			}
			else dataque.pop();
		}
		else dataque.pop();
	}
}

string getTime()
{
	time_t timep;
	time(&timep); //获取time_t类型的当前时间
	char tmp[64];
	strftime(tmp, sizeof(tmp), "%Y-%m-%d %H:%M:%S", localtime(&timep));//对日期和时间进行格式化
	return tmp;
}

float emtsave[720] = { 0 };
float emtvalue[360] = { 0 };
//float pga[66] = { 4, 58.83,256,256,256,256, 256, 256, 256, 58.83,  4, 4, 58.83, 256,  256,  256, 256, 256, 256, 256,58.83, 4, 58.83, 256, 256, 256, 256, 256, 256,  256, 4,58.83, 256, 256, 256, 256, 256, 256, 4, 58.83, 256, 256, 256, 256, 256, 4, 58.83, 256, 256, 256, 256, 4, 58.83, 256, 256, 256, 4, 58.83, 256, 256, 4, 58.83, 256,4,58.83, 4 };
float pga[240] = { 4, 40.11,256,256,256,256, 256, 256, 256, 40.11,  4, 4, 40.11, 256,  256,  256, 256, 256, 256, 256,40.11, 4, 40.11, 256, 256, 256, 256, 256, 256,  256, 4,40.11, 256, 256, 256, 256, 256, 256, 4, 40.11, 256, 256, 256, 256, 256, 4, 40.11, 256, 256, 256, 256, 4, 40.11, 256, 256, 256, 4, 40.11, 256, 256, 4, 40.11, 256,4,40.11, 4 };
//float pga[66] = { 4, 45, 45, 45, 45, 45, 45, 45, 45, 45, 4, 4, 45, 45, 45, 45, 45, 45, 45, 45, 45, 4, 45, 45, 45, 45, 45, 45, 45, 45, 4, 45, 45, 45, 45, 45, 45, 45, 4, 45, 45, 45, 45, 45, 45, 4, 45, 45, 45, 45, 45, 4, 45, 45, 45, 45, 4, 45, 45, 45, 4, 45, 45, 4, 45, 4};
//float pga[66] = { 1, 1,1,1,1,1,1,1,1,1,1, 1, 1, 1,  1,  1, 1, 1, 1, 1,1, 1, 1, 1, 1, 1, 1, 1, 1,  1, 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1, 1, 1, 1, 1, 1,1, 1, 1, 1, 1, 1, 1, 1,1, 1, 1,1,1, 1 };
//float pga[66] = { 1,4, 58.83,58.83,256,256,256,58.83, 58.83,  4,1,1,4, 58.83,58.83,256,256,256,58.83, 58.83,  4,1,4, 58.83,58.83,256,256,256,58.83, 58.83,1,4, 58.83,58.83,256,256,256,58.83,1,4, 58.83,58.83,256,256,256,1,4, 58.83,58.83,256,256,1,4, 58.83,58.83,256,1,4, 58.83,58.83,1,4, 58.83,1,4,1  };
//float pga[66] = { 1,4, 40.11,40.11,256,256,256,40.11, 40.11,  4,1,1,4, 40.11,40.11,256,256,256,40.11, 40.11,  4,1,4, 40.11,40.11,256,256,256,40.11, 40.11,1,4, 40.11,40.11,256,256,256,58.83,1,4, 40.11,40.11,256,256,256,1,4, 40.11,40.11,256,256,1,4, 40.11,40.11,256,1,4, 40.11,40.11,1,4, 40.11,1,4,1 };
string time_h;

void datacal()
{
	int i = 0, j = 0, k = 0, q = 1, number128 = 0;
	short int data_num = 720;
	unsigned char data4byte[4] = { 0 };
	for (i = 0; i < data_num; i++)
	{
		for (j = 0; j < 4; j++)
		{
			data4byte[j] = emtsavebyte[k];
			k++;
		}
		emtsave[i] = hex2dex_datap(data4byte);
		if (i == q)
		{
			emtvalue[number128] = 10 * (float(sqrt(pow(emtsave[q - 1], 2) + pow(emtsave[q], 2)))) / 67108864 / 480 / 1;// pga[number128];
			mycout << setprecision(6) << emtvalue[number128] << endl;
			q = q + 2;
			number128++;
		}
	}
	currenttime = clock();
	time_h = getTime();
	mycout << time_h << "运行时间：" << currenttime - starttime << "ms" << endl;
}

void stopsign()
{
	int a = 0;
	while (1)
	{
		cin >> a;
		if (a == 1)
		{
			ReadThreadLooping = FALSE;
		}
		else ReadThreadLooping = TRUE;
	}
}