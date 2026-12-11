//################################################################
//
// Please refer to the jdbcsetup.html document for an introduction to using the OneTick JDBC driver.
//
//################################################################

//################################################################
//
//      OneTickJdbcExample.java
//
// This example illustrates how to query OneTick database through OneTick JDBC driver.
//
// Command line arguments:
// [-context <The OneTick context to use.>],
// Default context is DEFAULT.
// [-username <Username used for authentication.>],
// Default is empty.
// [-password <Password for authentication.>],
// Default is empty.
// [-driver_config <Configuration file for OneTick JDBC driver.>],
// Default is empty.
// [-one_tick_config <The OneTick config file that the driver should use.>],
// Default is NULL.
// 
// When invoked, it presents you with a prompt (>).
// You can enter queries at the prompt.
// Multi-line queries are allowed - the query lines are concatenated until a command (such as 'go') is entered on a separate line.
//
//################################################################


import java.sql.*;
import java.lang.*;
import java.io.*;

public class OneTickJdbcExample {

	String query;
	String context = "";
	String username = "";
	String password = "";
	String driver_config = "";
	String one_tick_config = "";

	public static void main(String args[]) {

		OneTickJdbcExample example = new OneTickJdbcExample();

		System.out.println("Input an SQL query followed by 'go' on a separate line");

		if (!example.getArguments(args))
		{
			return;
		}

		System.out.println("query = " + example.query);
		
		// The following code can throw errors, so they must be caught.
		try{
			example.execute();
		}
		//Catch any exceptions that are thrown.
		catch(ClassNotFoundException e){
			e.printStackTrace();
		}
		catch(SQLException e){
			e.printStackTrace();
		}
	}

	// Execute
	void execute()throws SQLException,ClassNotFoundException
	{
		// Can be skipped. The OneTick JDBC driver supports the JDBC 4 approach to automatic driver
		// registration through the service provider mechanism.
		Class.forName("com.omd.jomd.OneTickJDBCDriver");
		
		String url_params_string = "";
		if(context.isEmpty() == false)
		{
			url_params_string = url_params_string + (url_params_string.isEmpty() ? "" : ",") + "\"context\":\"" + this.context + "\"";
		}
		if(username.isEmpty() == false)
		{
			url_params_string = url_params_string + (url_params_string.isEmpty() ? "" : ",") + "\"username\":\"" + this.username + "\"";
		}
		if(password.isEmpty() == false)
		{
			url_params_string = url_params_string + (url_params_string.isEmpty() ? "" : ",") + "\"password\":\"" + this.password + "\"";
		}
		if(driver_config.isEmpty() == false)
		{
			url_params_string = url_params_string + (url_params_string.isEmpty() ? "" : ",") + "\"driver_config\":\"" + this.driver_config + "\"";
		}
		if(one_tick_config.isEmpty() == false)
		{
			url_params_string = url_params_string + (url_params_string.isEmpty() ? "" : ",") + "\"one_tick_config\":\"" + this.one_tick_config + "\"";
		}
		
		Connection con; // The connection to the database.
		
		String connection_string = "jdbc:omd://" + (url_params_string.isEmpty() ? "" : "?params={" + url_params_string + "}");

		// Next, create a connection to the OneTick database, using connection string which will be intercepted by the OneTick JDBC driver.
		con = DriverManager.getConnection(connection_string);

		// Create an SQL statement.
		Statement stmt = con.createStatement();

		// Execute query.
		ResultSet srs = stmt.executeQuery(query);

		ResultSetMetaData rsmd = srs.getMetaData();
		int numberOfColumns = rsmd.getColumnCount();
		System.out.println(numberOfColumns);
		for (int i = 1; i <= numberOfColumns; i++)
			System.out.print(rsmd.getColumnName(i) + " ");
		System.out.println();

		while (srs.next())
		{
			for (int i = 1; i <= numberOfColumns; i++)
				System.out.print(srs.getString(i) + " ");
			System.out.println();
		}
		stmt.close();
		con.close();
	}

	// Retrieves command line arguments.
	//------------------------------------------------------------
	boolean getArguments(String args[])
	{
		boolean result = false;
		for (int i = 0; i < args.length; ++i)
		{
			if (!(args[i].startsWith("-") && i+1 < args.length))
			{
				System.out.println("Usage: [-context <The OneTick context to use.>] [-username <Username used for authentication.>] [-password <Password for authentication.>] [-driver_config <Configuration file for OneTick JDBC driver.>] [-one_tick_config <The OneTick config file that the driver should use.>]");
				System.out.println("Enter query at prompts, enter 'go' on a separate line to execute.");
				return false;
			}
			
			if(args[i].compareToIgnoreCase("-context")==0)
			{
				this.context = args[i+1];
			}
			else if(args[i].compareToIgnoreCase("-username")==0)
			{
				this.username = args[i+1];
			}
			else if(args[i].compareToIgnoreCase("-password")==0)
			{
				this.password = args[i+1];
			}
			else if(args[i].compareToIgnoreCase("-driver_config")==0)
			{
				this.driver_config = args[i+1];
			}
			else if(args[i].compareToIgnoreCase("-one_tick_config")==0)
			{
				this.one_tick_config = args[i+1];
			}
			else
			{
				System.out.println("Usage: [-context <The OneTick context to use.>] [-username <Username used for authentication.>] [-password <Password for authentication.>] [-driver_config <Configuration file for OneTick JDBC driver.>] [-one_tick_config <The OneTick config file that the driver should use.>]");
				System.out.println("Enter query at prompts, enter 'go' on a separate line to execute.");
				return false;
			}
			
			++i;
		}
		
		try
		{
			String tmp = new String();
			StringBuffer buf = new StringBuffer();
			BufferedReader c = new BufferedReader(new InputStreamReader(System.in));

			do
			{
				buf.append(tmp);
				System.out.print(">");
				System.out.flush();
				tmp = c.readLine();
			}
			while (tmp.compareToIgnoreCase("go") != 0);
			query = buf.toString();
			return true;
		}
		catch (IOException e)
		{
			e.printStackTrace();
			return false;
		}
	}
}

