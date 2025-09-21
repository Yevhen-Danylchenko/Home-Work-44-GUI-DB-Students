#include "Students.h"
#include "MyFunctions.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace HomeWork44GUIDB;

[STAThreadAttribute]

int main() 
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	HomeWork44GUIDB::Students form;
	Application::Run(%form);
	return 0;
}

