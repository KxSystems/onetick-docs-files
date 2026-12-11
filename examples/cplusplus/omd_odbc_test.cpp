/*
No parameters are required to run this test application executable file.
But you need to prepare something before to run. See below for detailed instructions 
for Windows & Linux/Unix

*************************************
In Linux/Unix - ( assuming ODBC driver manager is properly installed )

Create $HOME/.odbc.ini  file ( if does not exist)

Add the following lines:

[OMD_TEST_DSN]
Description  = A DSN for OmdODBCTest
Driver  = <install_dir>/one_market_data/one_tick/bin/omdodbc.so
Configuration = <client_setup_dir>/client_data/config/one_tick_config.txt
Context  = REMOTE

*********************************
In Windows

If this is the first run- then ODBC driver may need to be installed.  To do it run
<install_dir>/one_market_data/one_tick/bin/odbc_setup_driver.exe

Need to create a system DSN using "control panel/administrative tools/data sources(ODBC) " applet.  
Fill the edit boxes with the values  

DSN -->  OMD_TEST_DSN
Description --> A DSN for OmdODBCTest
Configuration --> <client_setup_dir>/client_data/config/one_tick_config.txt
Context  --> REMOTE


*/

#define  SQL_NOUNICODEMAP
#define  ODBCVER 0x0351

#ifdef WIN32
#include <windows.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sql.h>
#include <sqlext.h>
#include <string.h>
#ifdef WIN32
#define INT64 __int64
#define FLAG_INT64_TYPE "%I64d"
#else
#define INT64 long long
#define FLAG_INT64_TYPE "%lld"
#endif
#include <stdexcept>
#include <iostream>


char *cmdstr=NULL;

static void build_query_string(char const *symbol_file_name);
static void main_func (int argc, char const * const *argv);

void ShowErrors(SQLHANDLE henv,SQLHANDLE hdbc,SQLHANDLE hstmt)
{
	SQLCHAR state[6];
	SQLCHAR message[256];
	SQLSMALLINT msglen;
	SQLINTEGER error;
	while(SQL_SUCCEEDED(SQLError(henv,hdbc,hstmt,state,&error,message,255,&msglen)))
	{
		printf("Error:\nSQLSTATE=%s,Native error=%d,msg='%s'\n", state,(int)error,message);
	}
}
//********************************************************************************
void RunTest_1(HDBC hdbc) //Using SQLGetData to read data,rowsetSize>1
{
	const int ROWSET_SIZE=4;
	HSTMT hstmt=NULL;       // Statement handle
	SQLRETURN rc=SQLAllocHandle(SQL_HANDLE_STMT,hdbc,&hstmt);
	if (SQL_SUCCEEDED(rc))
	{
		SQLSetStmtOption(hstmt,SQL_ROWSET_SIZE,ROWSET_SIZE);
		rc=SQLExecDirect(hstmt,(unsigned char *)cmdstr,(SQLINTEGER)strlen(cmdstr));
		if (SQL_SUCCEEDED(rc))
		{
			SQLCHAR szData[100];
			SQLLEN cbData=0;
			for (rc=SQLExtendedFetch(hstmt,SQL_FETCH_NEXT,0,NULL,NULL); rc == SQL_SUCCESS; rc=SQLExtendedFetch(hstmt,SQL_FETCH_NEXT,0,NULL,NULL))
			{
				for (int pos=1;SQLSetPos(hstmt,pos,0,0)==SQL_SUCCESS;++pos)
				{
					printf("\n");
					for(int col=1;SQLGetData(hstmt,col,SQL_C_CHAR,szData,sizeof(szData),&cbData)== SQL_SUCCESS;++col)
					{
						if (cbData>0)
							printf("%s  ",(const char *)szData);
						else
							printf("NULL  ");
					}
				}
			}
		}
		else
		{
			printf("SQLExecDirect(hstmt,(unsigned char *)cmdstr,SQL_NTS) - failed rc=%d\n",rc);
			ShowErrors(NULL,NULL,hstmt);
		}
		rc=SQLFreeHandle(SQL_HANDLE_STMT,hstmt);
	}
	else
	{
		printf("rc=SQLAllocHandle(SQL_HANDLE_STMT,hdbc,&hstmt) - failed rc=%d\n",rc);
		ShowErrors(NULL,hdbc,NULL);
	}
}
//********************************************************************************
void RunTest_2(HDBC hdbc) //Using SQLGetData to read data,rowsetSize==1
{
	HSTMT hstmt=NULL;       // Statement handle
	SQLRETURN rc=SQLAllocHandle(SQL_HANDLE_STMT,hdbc,&hstmt);
	if (SQL_SUCCEEDED(rc))
	{
		rc=SQLExecDirect(hstmt,(unsigned char *)cmdstr,(SQLINTEGER)strlen(cmdstr));
		if (SQL_SUCCEEDED(rc))
		{
			SQLCHAR szData[100];
			SQLLEN cbData=0;
			for (rc=SQLExtendedFetch(hstmt,SQL_FETCH_NEXT,0,NULL,NULL); rc == SQL_SUCCESS; rc=SQLExtendedFetch(hstmt,SQL_FETCH_NEXT,0,NULL,NULL))
			{
				printf("\n");
				for(int col=1;SQLGetData(hstmt,col,SQL_C_CHAR,szData,sizeof(szData),&cbData)== SQL_SUCCESS;++col)
				{
					if (cbData>0)
						printf("%s  ",(const char *)szData);
					else
						printf("NULL  ");
				}
			}
		}
		else
		{
			printf("SQLExecDirect(hstmt,(unsigned char *)cmdstr,SQL_NTS) - failed rc=%d\n",rc);
			ShowErrors(NULL,NULL,hstmt);
		}
		rc=SQLFreeHandle(SQL_HANDLE_STMT,hstmt);
	}
	else
	{
		printf("rc=SQLAllocHandle(SQL_HANDLE_STMT,hdbc,&hstmt) - failed rc=%d\n",rc);
		ShowErrors(NULL,hdbc,NULL);
	}
}
//********************************************************************************
void RunTest_3(HDBC hdbc) //Using SQLBindCol to read data,rowsetSize>1,SQL_BIND_BY_COLUMN
{
	const int ROWSET_SIZE=4;
	HSTMT hstmt=NULL;       // Statement handle
	SQLRETURN rc=SQLAllocHandle(SQL_HANDLE_STMT,hdbc,&hstmt);
	if (SQL_SUCCEEDED(rc))
	{
		SQLSetStmtOption(hstmt,SQL_ROWSET_SIZE,ROWSET_SIZE);
		SQLSetStmtOption(hstmt,SQL_BIND_TYPE,SQL_BIND_BY_COLUMN);
		rc=SQLExecDirect(hstmt,(unsigned char *)cmdstr,(SQLINTEGER)strlen(cmdstr));
		if (SQL_SUCCEEDED(rc))
		{
			SQLSMALLINT numColumn=0;
			SQLNumResultCols(hstmt,&numColumn);
			char         **bindBuffers=NULL;
			SQLLEN   **lens=NULL;
			if (numColumn>0)
			{
				bindBuffers=new char*[numColumn];
				lens=new SQLLEN*[numColumn];
				for(SQLSMALLINT col=0;col<numColumn;++col)
				{
					bindBuffers[col]=new char[ROWSET_SIZE*100];
					lens[col]=new SQLLEN[ROWSET_SIZE];
					SQLBindCol(hstmt,col+1,SQL_C_CHAR,bindBuffers[col],100,lens[col]);
				}
				SQLULEN nRowCount=0;
				for (rc=SQLExtendedFetch(hstmt,SQL_FETCH_NEXT,0,&nRowCount,NULL); rc == SQL_SUCCESS; rc=SQLExtendedFetch(hstmt,SQL_FETCH_NEXT,0,&nRowCount,NULL))
				{
					for (int pos=0;pos<nRowCount;++pos)
					{
						printf("\n");
						for(SQLSMALLINT col=0;col<numColumn;++col)
						{
							if (lens[col][pos]>0)
								printf("%s  ",bindBuffers[col]+(pos*100));
							else
								printf("NULL  ");
						}
					}
				}
				for(SQLSMALLINT col=0;col<numColumn;++col)
				{
					delete[] bindBuffers[col];
					delete[] lens[col];
				}
				delete[] bindBuffers;
				delete[] lens;
			}
		}
		else
		{
			printf("SQLExecDirect(hstmt,(unsigned char *)cmdstr,SQL_NTS) - failed rc=%d\n",rc);
			ShowErrors(NULL,NULL,hstmt);
		}
		rc=SQLFreeHandle(SQL_HANDLE_STMT,hstmt);
	}
	else
	{
		printf("rc=SQLAllocHandle(SQL_HANDLE_STMT,hdbc,&hstmt) - failed rc=%d\n",rc);
		ShowErrors(NULL,hdbc,NULL);
	}
}
struct DATA_BUFFER
{
	DATA_BUFFER(short sqlType,bool bUnsigned,short rowsetSize)
	{
		_lens=new SQLLEN[rowsetSize];
		_unsigned=bUnsigned;
		_sqlType=sqlType;
		switch (sqlType)
		{
		case SQL_TINYINT:    _size=sizeof(char);            _buffer = new char[rowsetSize];break;  
		case SQL_SMALLINT:   _size=sizeof(short);           _buffer = new short[rowsetSize];break;      
		case SQL_INTEGER:    _size=sizeof(int);             _buffer = new int[rowsetSize];break;           
		case SQL_TIME:       _size=sizeof(TIME_STRUCT);     _buffer = new TIME_STRUCT[rowsetSize];break;
		case SQL_TIMESTAMP:  _size=sizeof(TIMESTAMP_STRUCT);_buffer = new TIMESTAMP_STRUCT[rowsetSize];break;
		case SQL_DOUBLE:     _size=sizeof(double);			_buffer  = new double[rowsetSize];  break;
		case SQL_BIGINT:     _size=sizeof(INT64);	        _buffer  = new INT64[rowsetSize]; 	break;
		default:
			_buffer=new char[rowsetSize*256];
			memset(_buffer,0,rowsetSize*256);
			_size=256;
			break;
		};
	}
	~DATA_BUFFER()
	{
		delete[] _lens;
		if (_buffer)
			delete [] (char*)_buffer;
	}
    short            _sqlType;
	bool             _unsigned;
	SQLLEN          *_lens;
	int              _size;
	void            *_buffer;
}; 
void RunTest_4(HDBC hdbc) //Using SQLBindCol to read data,rowsetSize>1,SQL_BIND_BY_COLUMN,reading data with their types 
{
	const int ROWSET_SIZE=4;
	HSTMT hstmt=NULL;       // Statement handle
	SQLRETURN rc=SQLAllocHandle(SQL_HANDLE_STMT,hdbc,&hstmt);
	if (SQL_SUCCEEDED(rc))
	{
		SQLSetStmtOption(hstmt,SQL_ROWSET_SIZE,ROWSET_SIZE);
		SQLSetStmtOption(hstmt,SQL_BIND_TYPE,SQL_BIND_BY_COLUMN);
		rc=SQLExecDirect(hstmt,(unsigned char *)cmdstr,(SQLINTEGER)strlen(cmdstr));

		if (SQL_SUCCEEDED(rc))
		{
			SQLSMALLINT numColumn=0;
			SQLNumResultCols(hstmt,&numColumn);
			DATA_BUFFER  **bindBuffers=NULL;
			if (numColumn>0)
			{
				bindBuffers=new DATA_BUFFER*[numColumn];
				for(SQLSMALLINT col=0;col<numColumn;++col)
				{
					SQLSMALLINT dt=0;
					SQLLEN  bUnsigned=0;
					SQLDescribeCol(hstmt,col+1,NULL,0,NULL,&dt,NULL,NULL,NULL);
					SQLColAttributes(hstmt,col+1,SQL_COLUMN_UNSIGNED,NULL,0,NULL,&bUnsigned);
					bindBuffers[col]=new DATA_BUFFER(dt,bUnsigned ? true : false, ROWSET_SIZE);
					SQLBindCol(hstmt,col+1,SQL_C_DEFAULT,bindBuffers[col]->_buffer,bindBuffers[col]->_size,bindBuffers[col]->_lens);
				}
				SQLULEN nRowCount=0;
				for (rc=SQLExtendedFetch(hstmt,SQL_FETCH_NEXT,0,&nRowCount,NULL); rc == SQL_SUCCESS; rc=SQLExtendedFetch(hstmt,SQL_FETCH_NEXT,0,&nRowCount,NULL))
				{
					for (int pos=0;pos<nRowCount;++pos)
					{
						printf("\n");
						for(SQLSMALLINT col=0;col<numColumn;++col)
						{
							if (bindBuffers[col]->_lens[pos]>0)
							{
								switch (bindBuffers[col]->_sqlType)
								{
								case SQL_TINYINT:   printf("%d  ",((char*)bindBuffers[col]->_buffer)[pos]); break;  
								case SQL_SMALLINT:  printf("%d  ",((short*)bindBuffers[col]->_buffer)[pos]); break;
								case SQL_INTEGER:  
									if (bindBuffers[col]->_unsigned)
										printf("%d  ",((unsigned int*)bindBuffers[col]->_buffer)[pos]); 
									else
										printf("%d  ",((int*)bindBuffers[col]->_buffer)[pos]); 
									break;  
								case SQL_TIME:
									{
										TIME_STRUCT *t=&(((TIME_STRUCT *)bindBuffers[col]->_buffer)[pos]);
										printf("%02d:%02d:%02d  ",t->hour,t->minute,t->second); 
									}
									break;  
								case SQL_TIMESTAMP: 
									{
										TIMESTAMP_STRUCT *t=&(((TIMESTAMP_STRUCT *)bindBuffers[col]->_buffer)[pos]);
										printf("%04d-%02d-%02d %02d:%02d:%02d.%03d  ",t->year,t->month,t->day, t->hour,t->minute,t->second,t->fraction/1000000); 
									}
									break;
								case SQL_DOUBLE:    printf("%0.8f  ",((double*)bindBuffers[col]->_buffer)[pos]); break;  
								case SQL_BIGINT:    printf(FLAG_INT64_TYPE" ",((INT64*)bindBuffers[col]->_buffer)[pos]); break;  
								default:		
									{
										char *p= (char*)bindBuffers[col]->_buffer;
									    printf("%s  ",p+256*pos); break;  
									}
								};
							}
							else
								printf("NULL  ");
						}
					}
				}
				for(SQLSMALLINT col=0;col<numColumn;++col)
				{
					delete bindBuffers[col];
				}
				delete[] bindBuffers;
			}
		}
		else
		{
			printf("SQLExecDirect(hstmt,(unsigned char *)cmdstr,SQL_NTS) - failed rc=%d\n",rc);
			ShowErrors(NULL,NULL,hstmt);
		}
		rc=SQLFreeHandle(SQL_HANDLE_STMT,hstmt);
	}
	else
	{
		printf("rc=SQLAllocHandle(SQL_HANDLE_STMT,hdbc,&hstmt) - failed rc=%d\n",rc);
		ShowErrors(NULL,hdbc,NULL);
	}
}
static void build_query_string(char const *symbol_file_name)
{
const static int max_line_length=2056;
char buffer[max_line_length];
	cmdstr=new char[1000000];
	strcpy(cmdstr,"SELECT VALUE from OTQ_FILES.vwap_test WHERE TIMESTAMP >='2003-12-01 9:30 EST5EDT' And TIMESTAMP<'2003-12-01 10:31:10 EST5EDT' AND SYMBOL_NAME IN (");
	int cur_len=strlen(cmdstr);

	FILE *file=fopen(symbol_file_name,"r");
	if (file==NULL)
	{
		throw std::runtime_error("Can not open symbol file");
	}
	int num_symbols=0;
	while(fgets(buffer,max_line_length,file)!=NULL)
	{
		if (buffer[0]=='#')
		{
			continue;
		}
		if (buffer[0]==0)
		{
			continue;
		}
		int length=strlen(buffer);
		if (isspace(buffer[length-1]))
		{
			buffer[length-1]=0; //remove new line
		}
		if (num_symbols > 0)
		{
			cmdstr[cur_len]=',';
			++cur_len;
		}
		++num_symbols;
		cmdstr[cur_len]='\'';
		++cur_len;
		char const *symbol_name_ptr=strstr(buffer,"::");
		if (symbol_name_ptr==NULL)
		{
			symbol_name_ptr=buffer;
		}
		else
		{
			symbol_name_ptr+=2;
		}
		
		strcpy(cmdstr+cur_len,symbol_name_ptr);
		cur_len+=strlen(symbol_name_ptr);
		cmdstr[cur_len]='\'';
		++cur_len;
	}
	if (feof(file)==0)
	{
		throw std::runtime_error("Error reading symbol file");
	}
	cmdstr[cur_len]=')';	
	
}
int main (int argc, char const * const *argv)
{
	try
	{
		main_func(argc,argv);
	}
	catch (std::exception &exception)
	{
		std::cerr << "Exception was thrown: " << exception.what();
		exit (EXIT_FAILURE);
	}
}
void main_func (int argc, char const * const *argv)
{
	char const *filename=NULL;
	if (argc==2)
	{
		filename=argv[1];	
	}
	else
	{
		printf("%s expects one parameter: <symbol file name>\n",argv[0]);
		throw std::runtime_error("Invalid parameters");
	}
	build_query_string(filename);	
	HENV henv=NULL;         // Environment   
	SQLRETURN rc=SQLAllocHandle(SQL_HANDLE_ENV,NULL,&henv);
	if (SQL_SUCCEEDED(rc))
	{
		rc=SQLSetEnvAttr(henv,SQL_ATTR_ODBC_VERSION,(SQLPOINTER*)SQL_OV_ODBC2,0);
		if (SQL_SUCCEEDED(rc))
		{
			HDBC hdbc=NULL;         // Connection handle
			rc=SQLAllocHandle(SQL_HANDLE_DBC,henv,&hdbc);
			if (SQL_SUCCEEDED(rc))
			{
				const char *DSN="OMD_TEST_DSN";
				rc=SQLConnect(hdbc,(SQLCHAR*)DSN,(SQLSMALLINT)strlen(DSN),NULL,0,NULL,0);
				if (SQL_SUCCEEDED(rc))
				{
			//		RunTest_1(hdbc);
			//		RunTest_2(hdbc);
			//		RunTest_3(hdbc);
					RunTest_4(hdbc);
					rc=SQLDisconnect(hdbc);
				}
				else
				{
					printf("SQLConnect(hdbc,(SQLCHAR*)DSN,strlen(DSN),NULL,0,NULL,0) - - failed rc=%d\n",rc);
					ShowErrors(NULL,hdbc,NULL);
				}
				rc=SQLFreeHandle(SQL_HANDLE_DBC,hdbc);
			}
			else
			{
				printf("SQLAllocHandle(SQL_HANDLE_DBC,henv,&hdbc) - - failed rc=%d\n",rc);
				ShowErrors(henv,NULL,NULL);
			}
		}
		else
		{
			printf("SQLSetEnvAttr(henv,SQL_ATTR_ODBC_VERSION,(SQLPOINTER*)SQL_OV_ODBC3,0) - - failed rc=%d\n",rc);
			ShowErrors(henv,NULL,NULL);
		}
		rc=SQLFreeHandle(SQL_HANDLE_ENV,henv);
	}
	else
		printf("SQLAllocHandle(SQL_HANDLE_ENV,NULL,&henv) - - failed rc=%d\n",rc);
}

