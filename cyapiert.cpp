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

queue<unsigned char> dataquep;
float hex2dex_datap(unsigned char value[4]);
void calldatathreadp();
void datacalp();
void stopsignp();
void ertmain();

ofstream mypcout("D:/ERTdata.txt");

BOOL ReadThreadLoopingp = TRUE;

/*int	main()
{
	void emtmain();
	void ertmain();
}
*/
//int	main()
void ertmain()
{
	ofstream mypcout("D:/ERTdata.txt");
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
		if ((USBdevice->ProductID) == 0x00F0)
		{
			cout << hex << USBdevice->ProductID << endl;
			break;
		}
		//else
			//exit(0);

	}
	CCyControlEndPoint* Ept;
	OVERLAPPED outOvLap, inOvLap;

	outOvLap.hEvent = CreateEvent(NULL, false, false, "CYUSB_OUT");
	inOvLap.hEvent = CreateEvent(NULL, false, false, "CYUSB_IN");

	UCHAR inBuf[512];
	ZeroMemory(inBuf, 512);
	UCHAR buffer[512] = { 0x00,0x15 };
	LONG length = 512;
	LONG inlen = 512;
	Ept->ReqCode = 0xAB;
	cout << endl;
	bool success = 1;

	if (opened)
	{
		UCHAR* outContext = USBdevice->BulkOutEndPt->BeginDataXfer(buffer, length, &outOvLap);
		USBdevice->BulkOutEndPt->WaitForXfer(&outOvLap, 200);
		USBdevice->BulkOutEndPt->FinishDataXfer(buffer, length, &outOvLap, outContext);
		cout << "开始" << endl;
		thread calltask(calldatathreadp);
		//thread stoptask(stopsign);
		calltask.detach();
		//stoptask.detach();
		while (1)
		{
			for (; ReadThreadLoopingp;)
			{

				Sleep(0);
				UCHAR* inContext = USBdevice->BulkInEndPt->BeginDataXfer(inBuf, inlen, &inOvLap);
				USBdevice->BulkInEndPt->WaitForXfer(&inOvLap, 10);
				success = USBdevice->BulkInEndPt->FinishDataXfer(inBuf, inlen, &inOvLap, inContext);

				if (success)
				{
					success = 0;
					for (i = 0; i < 456; i++)
					{
						dataquep.push(inBuf[i]);
					}
					memset(inBuf, 0, sizeof(inBuf));
				}
			}
		}
	}
	//return	0;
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

unsigned char ertsavebyte[960];
DWORD starttimep = GetTickCount64();
DWORD currenttimep = GetTickCount64();


void calldatathreadp()
{
	int i = 0;
	while (1)
	{
		while (dataquep.empty()) { Sleep(0); continue; }
		if (dataquep.front() == 0x55)
		{
			//cout << "1  " << (int)dataque.front() << endl;
			dataquep.pop();
			while (dataquep.empty()) { Sleep(0); }
			if (dataquep.front() == 0x55)
			{
				//cout << "2  " << (int)dataque.front() << endl;
				dataquep.pop();
				while (1)
				{
					while (dataquep.empty()) { Sleep(0); }
					ertsavebyte[i] = dataquep.front();
					dataquep.pop();
					i++;
					if (i == 960)
					{
						i = 0;
						while (dataquep.empty()) { Sleep(0); }
						if (dataquep.front() == 0xAA)
						{
							//cout << (int)dataque.front() << endl;
							dataquep.pop();
							datacalp();
							currenttimep = GetTickCount64();
							break;
						}
						else
						{
							memset(ertsavebyte, 0, sizeof(ertsavebyte));
							break;
						}
					}
				}
			}
			else dataquep.pop();
		}
		else dataquep.pop();
	}
}

string getTimep()
{
	time_t timep;
	time(&timep); //获取time_t类型的当前时间
	char tmp[64];
	strftime(tmp, sizeof(tmp), "%Y-%m-%d %H:%M:%S", localtime(&timep));//对日期和时间进行格式化
	return tmp;
}

float ertsave[240] = { 0 };
float ertvalue[120] = { 0 };
//float pga[128] = { 1,1,2,4,10,10,10,10,10,10,10,10,4,2,1,1,1,1,1,1,2,4,10,10,10,10,10,10,10,10,4,2,4,2,1,1,1,1,2,4,10,10,10,10,10,10,10,10,10,10,4,2,1,1,1,1,2,4,10,10,10,10,10,10,10,10,10,10,4,2,1,1,1,1,2,4,10,10,10,10,10,10,10,10,10,10,4,2,1,1,1,1,2,4,10,10,10,10,10,10,10,10,10,10,4,2,1,1,1,1,2,4,2,4,10,10,10,10,10,10,10,10,4,2,1,1,1,1 };

string time_hp;

void datacalp()
{
	int i = 0, j = 0, k = 0, q = 1, number128 = 0;
	short int data_num = 240;
	unsigned char data4byte[4] = { 0 };
	for (i = 0; i < data_num; i++)
	{
		for (j = 0; j < 4; j++)
		{
			data4byte[j] = ertsavebyte[k];
			k++;
		}
		ertsave[i] = hex2dex_datap(data4byte);
		if (i == q)
		{
			ertvalue[120] = 10 * (float(sqrt(pow(ertsave[q - 1], 2) + pow(ertsave[q], 2)))) / 67108864 / 64000 / 1;// pga[number128];
			mypcout << setprecision(6) << ertvalue[120] << endl;
			q = q + 2;
			number128++;
		}
	}
	time_hp = getTimep();
	mypcout << time_hp << "运行时间：" << currenttimep - starttimep << "ms" << endl;
}

void stopsignp()
{
	int a = 0;
	while (1)
	{
		cin >> a;
		if (a == 1)
		{
			ReadThreadLoopingp = FALSE;
		}
		else ReadThreadLoopingp = TRUE;
	}
}