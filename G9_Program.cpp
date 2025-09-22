/*
	Design a food ordering system for a restaurant 
	to computerise the food order entry and processing
	for dine-in customers and restaurant staff
	to reduce manpower cost and overcome difficulties during peak hours
 */
#include <iostream>
#include <iomanip>
#include <cctype>
#include <cstring>
#include <ctime>
#include <fstream>
using namespace std;

#define TABLE_NUM 20		// total number of tables in the restaurant is 20
#define FOOD_SIZE 30		// total number of food items served is 30
#define NAME_LEN 31			// maximum length of a food item name is 30 characters
#define SVCS_CHARGE 0.1		// service charge
#define GST_CHARGE 0.06		// GST charge

typedef struct
{
	int code;
	char name[NAME_LEN];
	int quantity;
	double price;
	double total_price;
} FOOD_ITEM;

typedef struct
{
	int table_num;
	double total_pay;
} TABLE_ORDER;	

typedef struct
{
	int total_items;
	FOOD_ITEM cust_items[FOOD_SIZE];
	TABLE_ORDER cust_table;
} CUSTOMER_ORDER;					

// Function prototypes for customer menu
void cust_menu(TABLE_ORDER order, FOOD_ITEM order_items[], int index, FOOD_ITEM menu_items[], int size);
void display_menu(FOOD_ITEM menu_items[], int size);
int read_item(FOOD_ITEM order_items[], int index);
int check_repeat(FOOD_ITEM order_items[], int index);
void display_cart(TABLE_ORDER order, FOOD_ITEM order_items[], int index, FOOD_ITEM menu_items[], int size);
TABLE_ORDER compute_pay(TABLE_ORDER order, FOOD_ITEM order_items[], int index);
void kitchen_order(TABLE_ORDER order, FOOD_ITEM order_items[], int index);
void write_bill(TABLE_ORDER order, FOOD_ITEM order_items[], int index);
void display_time(ofstream &out_file);
void write_order(TABLE_ORDER order, FOOD_ITEM order_items[], int index);

// Function prototypes for staff menu
void staff_menu(FOOD_ITEM menu_items[], int size, CUSTOMER_ORDER order_list[], int order_seq);
int get_order(FOOD_ITEM menu_items[], int size, CUSTOMER_ORDER order_list[], int order_seq);
void compute_pay(CUSTOMER_ORDER order_list[], int order_seq);
void kitchen_staff(CUSTOMER_ORDER order_list[], int order_seq);
int reorganise_order(CUSTOMER_ORDER order_list[], int order_seq, int order_left);
void waiter(CUSTOMER_ORDER order_list[], int order_seq);
void display_order(CUSTOMER_ORDER order_list[], int order_seq);
void display_bill(CUSTOMER_ORDER order_list[], int order_seq);

int main()
{
	ifstream in_file("Menu_items.txt");
	
	if (!in_file)
		cout << "Error opening input file for reading menu items.\n";
	else
	{
		TABLE_ORDER order;
		FOOD_ITEM order_items[FOOD_SIZE], menu_items[FOOD_SIZE];
		CUSTOMER_ORDER order_list[TABLE_NUM];
		
		int index = 0, order_seq = 0;
		char answer;
		time_t current_time = time(NULL);
		
		int i = 0;
		in_file >> menu_items[i].code;
		while (in_file)
		{
			in_file >> menu_items[i].price;
			fflush(stdin);
			in_file.getline(menu_items[i].name, NAME_LEN);
		
			i++;
			in_file >> menu_items[i].code;
		}
		in_file.close();
		
		cout << "\n\t\tWelcome to Kaki Corner Restaurant!\n";
		do
		{
			cout << "\n\t\t******************************************";
			cout << "\n\t\t**\tKaki Corner Restaurant Menu\t**";
			cout << "\n\t\t******************************************\n";
			cout << "\n\t\t[1] Customer login";
			cout << "\n\t\t[2] Staff login";
			cout << "\n\t\t[3] Quit\n\n";
			cout << "\t\t------------------------------------------\n";
			cout << "\t\t\t " << ctime(&current_time);
			cout << "\t\t------------------------------------------\n\n";
			do
			{
				cout << "\tPlease enter your option --> ";
				cin >> answer;
				
				if (!isdigit(answer))
					cout << "\tPlease enter a valid digit for your option.\n\n";
			} while (!isdigit(answer));
			cout << "\n\n";
	
			switch (answer)
			{
				case '1' : cust_menu(order, order_items, index, menu_items, FOOD_SIZE); break;
				case '2' : staff_menu(menu_items, FOOD_SIZE, order_list, order_seq); break;
				case '3' : break;
				default	 : cout << "\tWrong selection.\n"; break;
			}
		} while (answer != '3');
	}
}

/*
	Display menu for customer to order food
	Pre:	order, order_items, index, menu_items and size are defined.
			Library iostream is included.
			Library ctime is included.
			Library cctype is included.
 */
void cust_menu(TABLE_ORDER order, FOOD_ITEM order_items[], int index, FOOD_ITEM menu_items[], int size)
{
	char choice;
	order.table_num = 0;	
	time_t current_time = time(NULL);
	
	do
	{	
		cout << "\n\t\t******************************************";
		cout << "\n\t\t**\tKaki Corner Restaurant Menu\t**";
		cout << "\n\t\t******************************************\n\n";
		cout << "\t\t<1> Read Food Menu.\n";
		cout << "\t\t<2> Order Food.\n";
		cout << "\t\t<3> View Cart.\n";
		cout << "\t\t<4> Confirm Order.\n";
		cout << "\t\t<5> Quit.\n\n";
		cout << "\t\t------------------------------------------\n";
		cout << "\t\t\t " << ctime(&current_time);
		cout << "\t\t------------------------------------------\n\n";
		do
		{
			cout << "\tPlease enter your option --> ";
			cin >> choice;
			
			if (!isdigit(choice))
				cout << "\tPlease enter a valid digit four your option.\n\n";
		} while (!isdigit(choice));		
		cout << "\n\n";
	
		switch (choice)
		{
			case '1': 
			    display_menu(menu_items, FOOD_SIZE);
			case '2': 
				if (order.table_num == 0)	// Customers only have to enter table number once, as table number cannot be 0
				{
					do
					{
						cout <<"\n\tPlease enter the table number: ";
						cin >> order.table_num;
						
						if(order.table_num <= 0 || order.table_num > TABLE_NUM)
							cout << "\tPlease enter a valid table number.\n\n";
					} while (order.table_num <= 0 || order.table_num > TABLE_NUM);	
				} 
				index = read_item(order_items, index);
			case '3': 
				display_cart(order, order_items, index, menu_items, FOOD_SIZE);
			 	break;
			case '4': 
				if (index <= 0)
					cout << "\tYour cart is empty.\n";
				else
				{
					cout << "\t\tYour order is placed successfully!\n\t\tThank you for ordering.\n\n";
				
					kitchen_order(order, order_items, index);
					write_bill(order, order_items, index);
					write_order(order, order_items, index);
				
					choice = '5';
					break;
				}
			case '5': 
				break;
			default: 
				cout <<"\tWrong selection.\n";
				break;
		} 
	} while(choice != '5');
}

/* 
	Display all the food items served in the restaurant 
	with food item codes, names and prices
	Pre:	menu_items and size are defined.
			Library iostream is included.
			Library iomanip is included.
 */
void display_menu(FOOD_ITEM menu_items[], int size)
{
	cout << "\n\t\t=================================================="
		 << "\n\t\t\t Kaki Corner Restaurant Food Menu"
		 << "\n\t\t==================================================" 
		 << "\n\t\t Code\t\tItem\t\t\tPrice(RM)"
		 << "\n\t\t==================================================\n";
	
	cout << fixed << setprecision(2);		 
	cout << "\n\t\t\t\t* Appetizer *\n";
	for (int i = 0; i < 4; i++)
	{
		cout << "\t\t" << right << setw(4) << menu_items[i].code << "\t"
			 << left << setw(NAME_LEN) << menu_items[i].name << "\t"
			 << right << setw(7) << menu_items[i].price << endl;	
	}
	
	cout << "\n\t\t\t\t* Burger *\n";
	for (int i = 4; i < 8; i++)
	{
		cout << "\t\t" << right << setw(4) << menu_items[i].code << "\t"
			 << left << setw(NAME_LEN) << menu_items[i].name << "\t"
			 << right << setw(7) << menu_items[i].price << endl;	
	}
	
	cout << "\n\t\t\t\t* Pizza *\n";
	for (int i = 8; i < 14; i++)
	{
		cout << "\t\t" << right << setw(4) << menu_items[i].code << "\t"
			 << left << setw(NAME_LEN) << menu_items[i].name << "\t"
			 << right << setw(7) << menu_items[i].price << endl;	
	}
	
	cout << "\n\t\t\t\t* Pasta *\n";
	for (int i = 14; i < 18; i++)
	{
		cout << "\t\t" << right << setw(4) << menu_items[i].code << "\t"
			 << left << setw(NAME_LEN) << menu_items[i].name << "\t"
			 << right << setw(7) << menu_items[i].price << endl;	
	}
	
	cout << "\n\t\t\t\t* Sides *\n";
	for (int i = 18; i < 23; i++)
	{
		cout << "\t\t" << right << setw(4) << menu_items[i].code << "\t"
			 << left << setw(NAME_LEN) << menu_items[i].name << "\t"
			 << right << setw(7) << menu_items[i].price << endl;	
	}
	
	cout << "\n\t\t\t\t* Sweet Stuff *\n";
	for (int i = 23; i < FOOD_SIZE; i++)
	{
		cout << "\t\t" << right << setw(4) << menu_items[i].code << "\t"
			 << left << setw(NAME_LEN) << menu_items[i].name << "\t"
			 << right << setw(7) << menu_items[i].price << endl;	
	}		
	cout << "\t\t==================================================\n";
}

/* 
	Read the food item code and quantity desired from the customer
	Pre:	order_items and index are defined.
			Library iostream is included.
 */
int read_item(FOOD_ITEM order_items[], int index)
{		
	if (index >= FOOD_SIZE)
		cout << "\tYour cart is full.\n"; 
	else
	{	
		do
		{
			cout <<"\n\tPlease enter the food item code: ";
			cin >> order_items[index].code;
			
			if (order_items[index].code < 1 || order_items[index].code > FOOD_SIZE)
				cout << "\tPlease enter a valid food item code shown in the menu.\n";
		} while (order_items[index].code < 1 || order_items[index].code > FOOD_SIZE);
		
		do
		{
			cout <<"\n\tPlease enter the quantity: ";
			cin >> order_items[index].quantity;	
			
			if(order_items[index].quantity <= 0)
				cout << "\tPlease enter a valid non-zero integer for quantity.\n";
		} while (order_items[index].quantity <= 0);
			
		index = check_repeat(order_items, index);
	}	
		
	return index;
}

/* 
	Check and update the details of the same food item 
	if the particular item is ordered repeatedly
	Pre:	order_items and index are defined.
 */
int check_repeat(FOOD_ITEM order_items[], int index)
{
	bool is_repeat = false;
	
	if (index == 0)
		index++;
	else
	{
		int i = 0;
		while (!is_repeat && i < index)
		{
			if (order_items[index].code == order_items[i].code)
			{
				is_repeat = true;
				order_items[i].quantity += order_items[index].quantity;
			}
			else
				i++;
		}
		if (!is_repeat)
			index++;
	}
	
	return index;
}

/* 
	Display the customer's current cart with order details 
	Pre:	order, order_items, index, menu_items and size are defined.
			Library iostream is included.
			Library cstring is included.
			Library iomanip is included.
 */
void display_cart(TABLE_ORDER order, FOOD_ITEM order_items[], int index, FOOD_ITEM menu_items[], int size)
{
	if (index <= 0)
	{
		cout << "\tYour cart is empty.\n";
		return;
	}
	else
	{
		cout << "\n\t\t\t\t\tTable No. " << order.table_num
			 << "\n\t------------------------------------------------------------------------------"
			 << "\n\tCode\t"<< left << setw(NAME_LEN) << " Order Item" << "\t\tQuantity\tPrice\t Total"
			 << "\n\t------------------------------------------------------------------------------\n";
			 
		for (int i = 0; i < index; i++)
		{
			strcpy(order_items[i].name, menu_items[order_items[i].code - 1].name);
			order_items[i].price = menu_items[order_items[i].code - 1].price;
			order_items[i].total_price = order_items[i].quantity * order_items[i].price;
			
			cout << "\t" << right << setw(3) << order_items[i].code << "\t"
				 << left << setw(NAME_LEN) << order_items[i].name << "\t\t"
			 	 << right << setw(8) << order_items[i].quantity << "\t"
				 << setw(5) << fixed << setprecision(2) << order_items[i].price << "\t"
				 << right << setw(6) << fixed << setprecision(2) << order_items[i].total_price << endl;
	    }
	    order = compute_pay(order, order_items, index);
	    
	    cout << "\t------------------------------------------------------------------------------\n"
			 << "\t" << left << setw(72) << "Total" << right << setw(6) << fixed << setprecision(2) << order.total_pay << endl;
	}
}

/* 
	Compute the total amount of money the customer has to pay
	for food item(s) ordered 
	Pre:	order, order_items and index are defined.
 */
TABLE_ORDER compute_pay(TABLE_ORDER order, FOOD_ITEM order_items[], int index)
{
	order.total_pay = 0;
	
	for (int i = 0; i < index; i++)
		order.total_pay += order_items[i].total_price;
		
	return order;
}

/* 
	Write the customer order details to a text file 
	for kitchen staff to prepare and cook
	Pre:	order, order_list and index are defined.
			Library fstream is included.
			Library iomanip is included.
 */
void kitchen_order(TABLE_ORDER order, FOOD_ITEM order_items[], int index)
{
	ofstream out_file("Kitchen Order.txt", ios::app);
	
	if (!out_file)
		cout << "Error opening output file for sending order to kitchen staff." << endl;
	else
	{	
		out_file << "\n\t==============================================================\n\t\t\t";
		display_time(out_file);
		out_file << "\t--------------------------------------------------------------"
				 << "\n\t\t\t\t\tTable No. " << order.table_num
			 	 << "\n\t--------------------------------------------------------------"
				 << "\n\tCode\t"<< left << setw(NAME_LEN) << " Order Item" << "\t\tQuantity"
				 << "\n\t--------------------------------------------------------------\n";
		
		for (int i = 0; i < index; i++)			
			out_file << "\t" << right << setw(3) << order_items[i].code << "\t"
				 	 << left << setw(NAME_LEN) << order_items[i].name << "\t\t"
			 	 	 << right << setw(8) << order_items[i].quantity << endl;		
		
		out_file.close();		
	}
}

/* 
	Write and record the customers' bill with order details
	to a text file for waiter references
	Pre:	order, order_items and index are defined.
			Library fstream is included.
			Library iomanip is included.
 */
void write_bill(TABLE_ORDER order, FOOD_ITEM order_items[], int index)
{
	ofstream out_file("Bill.txt", ios::app);
	
	if (!out_file)
		cout << "Error opening output file for writing bill." << endl;
	else
	{	
		out_file << "\t\t\t\tK A K I   C O R N E R" << endl;
		out_file << "\t\t\t\t 1, Jalan Kaki Kecil," << endl;
		out_file << "\t\t\t\t  Taman Kaki Besar,  " << endl;
		out_file << "\t\t\t\t 51200, Kuala Lumpur." << endl;
		out_file << "\t\t\t\t  Tel: 03-9134 1904" << endl;
		out_file << endl;
		out_file << endl;
		out_file << "Served by Khong Rong En\t\t";
		display_time(out_file);
    	out_file << "Table: " << order.table_num << endl;
		out_file << "------------------------------------------------------------------" << endl;
		out_file << "Code\t\tOrder Item\t\t\t\tQuantity" << setw(15) << "Price" << endl;
		out_file << "------------------------------------------------------------------" << endl;
		
		for (int i = 0; i < index; i++)
		{
			out_file << right << setw(3) << order_items[i].code << "\t";
			out_file << left << setw(NAME_LEN) << order_items[i].name << "\t"; 
			out_file << right << setw(5) << order_items[i].quantity;
			out_file << fixed << setprecision(2) << setw(18) << order_items[i].total_price << endl;			
		}
		
		order = compute_pay(order, order_items, index);
		double service_charge = order.total_pay * SVCS_CHARGE;
		double gst_charge = order.total_pay * GST_CHARGE;
		double grand_total = order.total_pay + service_charge + gst_charge;
		
		out_file << "------------------------------------------------------------------" << endl;
		out_file << right << setw(50) << "Sub Total" << fixed << setprecision(2) << setw(15) << order.total_pay << endl;
		out_file << right << setw(50) << "Service Charge (10%)" << setprecision(2) << setw(15) << service_charge << endl;
		out_file << right << setw(50) << "GST Charge (6%)" << setprecision(2) << setw(15) << gst_charge << endl; 
		out_file << "------------------------------------------------------------------" << endl;
		out_file << right << setw(50) << "Total" << setprecision(2) << setw(15) << grand_total << endl;
		out_file << endl; 
		out_file << "====================Thanks for supporting us!=====================" << endl;
		out_file << "=======================Have a nice day :)=========================" << endl;
		out_file << "\n\n\n";
		
		out_file.close();
	}			 
}

/* 
	Display the current time on the text file
	Pre:	out_file is defined.
			Library iomanip is included.
			Library ctime is included.
 */
void display_time(ofstream &out_file)
{	
	time_t now = time(0); 
	tm* ltm = localtime(&now);  
	
	// Print time in hour:minute 
	out_file << ltm->tm_hour << ":" << ltm->tm_min << ":" << ltm->tm_sec << setw(16);
	
	// Print the date in day / month / year 
	out_file << ltm->tm_mday << " / "; 
	out_file << 1 + ltm->tm_mon << " / ";  
	out_file << 1900 + ltm->tm_year << endl; 
}

/* 
	Write and record the customer order details to a text file 
	for data transfer purpose for staff references
	Pre:	order, order_items and index are defined.
			Library fstream is included.
			Library iomanip is included.
 */
void write_order(TABLE_ORDER order, FOOD_ITEM order_items[], int index)
{
	ofstream out_file("Customer Order.txt", ios::app);
	
	if (!out_file)
		cout << "Error opening output file for writing order details." << endl;
	else
	{
		for (int i = 0; i < index; i++)
			out_file << order.table_num << " "
					 << order_items[i].code << " " 
					 << order_items[i].quantity << endl;
					 
		out_file.close();
	}	
}

/*
	Display menu for restaurant staff including kitchen staff and waiters
	Pre:	menu_items, size, order_list and order_seq are defined.
			Library ctime is included.
			Library cctype is included.
 */
void staff_menu(FOOD_ITEM menu_items[], int size, CUSTOMER_ORDER order_list[], int order_seq)
{
	char choice;
	time_t current_time = time(NULL);
	
	do
	{		
		cout <<"\n\t\t******************************************";
		cout <<"\n\t\t**\tKaki Corner Restaurant Menu\t**";
		cout <<"\n\t\t******************************************\n\n";
		cout <<"\t\t<1> Kitchen Staff\n";
		cout <<"\t\t<2> Waiter\n";
		cout <<"\t\t<3> Quit\n\n";
		cout << "\t\t-------------------------------------------\n";
		cout << "\t\t\t" << ctime(&current_time);
		cout << "\t\t-------------------------------------------\n\n";
		do
		{
			cout << "\tPlease enter your option --> ";
			cin >> choice;
			
			if (!isdigit(choice))
				cout << "\tPlease enter a valid digit for choice.\n\n";
		} while (!isdigit(choice));
		cout <<"\n\n";
	
		order_seq = get_order(menu_items, size, order_list, order_seq);  
		compute_pay(order_list, order_seq);
		
		switch (choice)
		{
			case '1': kitchen_staff(order_list, order_seq); break;
			case '2': waiter(order_list, order_seq); break;
			case '3': break;		 						
			default	: cout << "\tWrong selection.\n" << endl; break;	
		} 
	} while (choice != '3');
}

/*
	Read the customer order details from text file
	Pre:	menu_items, size, order_list and order_seq are defined.
			Library fstream is included.
			Library cstring is included.
 */
int get_order(FOOD_ITEM menu_items[], int size, CUSTOMER_ORDER order_list[], int order_seq)
{
	ifstream in_file("Customer Order.txt");
	
	if(!in_file)	
		cout << "Error opening input file for reading order details.\n";
	else
	{	
		int k = 0, i = 0;
		in_file >> order_list[k].cust_table.table_num;
		while (in_file)
		{
			if (order_list[k].cust_table.table_num == order_list[k - 1].cust_table.table_num)
				k--;
			else
			{
				order_list[k - 1].total_items = i;
				i = 0;
			}
			
			in_file >> order_list[k].cust_items[i].code;
			in_file >> order_list[k].cust_items[i].quantity;
		
			strcpy(order_list[k].cust_items[i].name, menu_items[order_list[k].cust_items[i].code - 1].name);
			order_list[k].cust_items[i].price = menu_items[order_list[k].cust_items[i].code - 1].price;
			order_list[k].cust_items[i].total_price = order_list[k].cust_items[i].quantity * order_list[k].cust_items[i].price;
			
			i++;
			k++;
			in_file >> order_list[k].cust_table.table_num;
		}		
		order_list[k - 1].total_items = i;
		order_seq = k;
		
		in_file.close();
	}	
	
	return order_seq;
}

/* 
	Compute the total amount of money the customer has to pay
	Pre:	order_list and order_seq are defined.
 */
void compute_pay(CUSTOMER_ORDER order_list[], int order_seq)
{
	for (int k = 0; k < order_seq; k++)
	{
		order_list[k].cust_table.total_pay = 0;
		
		for (int i = 0; i < order_list[k].total_items; i++ )
			order_list[k].cust_table.total_pay += order_list[k].cust_items[i].total_price;
	}
}

/*
	Display menu for kitchen staff to view orders and reorganise order items
	Pre:	order_list and order_seq are defined.
			Library ctime is included.
			Library cctype is included.
 */
void kitchen_staff(CUSTOMER_ORDER order_list[], int order_seq)
{
	char choice;
	int order_left = order_seq;
	time_t current_time = time(NULL);
		
		do
		{		
		cout << "\n\t\t******************************************";
		cout << "\n\t\t**\tKaki Corner Restaurant Menu\t**";
		cout << "\n\t\t******************************************";
		cout << "\n\t\t------------- Kitchen Staff --------------\n\n";
		cout << "\t\t<1> View Order.\n";
		cout << "\t\t<2> Reorganise Order.\n";
		cout << "\t\t<3> Quit.\n\n";
		cout << "\t\t-------------------------------------------\n";
		cout << "\t\t\t" << ctime(&current_time);
		cout << "\t\t-------------------------------------------\n\n";
		do
		{
			cout << "\tPlease enter your option --> ";
			cin >> choice;
			
			if (!isdigit(choice))
				cout << "\tPlease enter a valid digit for choice.\n\n";
		} while (!isdigit(choice));
		cout <<"\n\n";
		
		switch (choice)
		{
			case '1': display_order(order_list, order_seq); break;
			case '2': order_left = reorganise_order(order_list, order_seq, order_left); break;
			case '3': break;		 						
			default	: cout << "\tWrong selection.\n" << endl; break;	
		} 
	} while (choice != '3');
}

/*
	Reorganise and sum up the same food items ordered for a number of customer orders
	to ease the food preparation for the kitchen staff
	Pre:	order_list, order_seq and order_left are defined.
			Library cstring is included.
			Library iostream is included.
 */
int reorganise_order(CUSTOMER_ORDER order_list[], int order_seq, int order_left)
{
	FOOD_ITEM arranged_items[FOOD_SIZE];
	
	cout << "\t\tCurrent Order List:\n"
		 << "\n\t\tOrder Number\tTable Number"
		 << "\n\t\t------------------------------\n";
		 
	for (int i = order_seq - order_left; i < order_seq; i++)
		cout << "\t\t " << right << setw(7) << i + 1 << setw(5) << " "
			 << "\t" << right << setw(6) << order_list[i].cust_table.table_num << endl;
	cout << "\t\t------------------------------\n";
	
	int reorganise_num;
	do
	{
		cout << "\n\tPlease enter the amount of orders to reorganise: ";
		cin >> reorganise_num;
		
		if (reorganise_num <= 0 || reorganise_num > order_left)
			cout << "\tPlease enter a valid number.\n";
	} while (reorganise_num <= 0 || reorganise_num > order_left);
	cout << "\n\n";
		
	for (int i = 0; i < FOOD_SIZE; i++)		
	{
		arranged_items[i].code = i;			// initialisation
		arranged_items[i].quantity = 0;
	}
	
	for (int i = order_seq - order_left; i <  order_seq - order_left + reorganise_num; i++)
	{
		for (int j = 0; j < order_list[i].total_items; j++)		
		{
			arranged_items[order_list[i].cust_items[j].code].quantity += order_list[i].cust_items[j].quantity;	
			strcpy(arranged_items[order_list[i].cust_items[j].code].name, order_list[i].cust_items[j].name);
		}
	}
	
	cout << "\n\tReorganised Order Items for " << reorganise_num << " Customer Orders:"
		 << "\n\t----------------------------------------------------------"
		 << "\n\tCode\t"<< left << setw(NAME_LEN) << " Order Item" << "\t\tQuantity"
		 << "\n\t----------------------------------------------------------\n";
	
	for (int i = 0; i < FOOD_SIZE; i++)
		if (arranged_items[i].quantity != 0)
			cout << "\t" << right << setw(3) << arranged_items[i].code << "\t"
				 << left << setw(NAME_LEN) << arranged_items[i].name << "\t\t"
		 		 << right << setw(8) << arranged_items[i].quantity << endl;
		 			 
	cout << "\t----------------------------------------------------------";
	cout << "\n\n";
	
	return order_left - reorganise_num;
}

/*
	Display menu for waiters to view orders and generate bills
	for serving customers
	Pre:	order_list and order_seq are defined.
			Library ctime is included.
			Library cctype is included.
 */
void waiter(CUSTOMER_ORDER order_list[], int order_seq)
{
	char choice;
	time_t current_time = time(NULL);
	
	do
	{		
		cout << "\n\t\t******************************************";
		cout << "\n\t\t**\tKaki Corner Restaurant Menu\t**";
		cout << "\n\t\t******************************************";
		cout << "\n\t\t----------------- Waiter -----------------\n\n";
		cout << "\t\t<1> View Order.\n";
		cout << "\t\t<2> View Bill.\n";
		cout << "\t\t<3> Quit.\n\n";
		cout << "\t\t-------------------------------------------\n";
		cout << "\t\t\t" << ctime(&current_time);
		cout << "\t\t-------------------------------------------\n\n";
		do
		{
			cout << "\tPlease enter your option --> ";
			cin >> choice;
			
			if (!isdigit(choice))
				cout << "\tPlease enter a valid digit for choice.\n\n";
		} while (!isdigit(choice));
		cout <<"\n\n";
		
		switch (choice)
		{
			case '1': display_order(order_list, order_seq); break;
			case '2': display_bill(order_list, order_seq); break;
			case '3': break;		 						
			default	: cout << "\tWrong selection.\n" << endl; break;	
		} 
	} while (choice != '3');
}

/* 
	Display the customer order details which the staff wants to read 
	to serve the customers with correct order sequence and table number
	Pre:	menu_items, size, order_list and order_seq are defined.
			Library iostream is included.
			Library cstring is included.
			Library iomanip is included.
 */
void display_order(CUSTOMER_ORDER order_list[], int order_seq)
{	
	cout << "\t\tCurrent Order List:\n"
		 << "\n\t\tOrder Number\tTable Number"
		 << "\n\t\t------------------------------\n";
		 
	for (int i = 0; i < order_seq; i++)
		cout << "\t\t " << right << setw(7) << i + 1 << setw(5) << " "
			 << "\t" << right << setw(6) << order_list[i].cust_table.table_num << endl;		 
	cout << "\t\t------------------------------\n";
	
	int order_num;
	do
	{
		cout << "\n\tPlease enter order number to view order: ";
		cin >> order_num;
		
		if (order_num <= 0 || order_num > order_seq)
			cout << "\tPlease enter a valid order number shown above.\n";
	} while (order_num <= 0 || order_num > order_seq);
	cout << "\n\n";
	
	cout << "\n\t\t\t\t\tTable No. " << order_list[order_num - 1].cust_table.table_num
		 << "\n\t------------------------------------------------------------------------------"
		 << "\n\tCode\t"<< left << setw(NAME_LEN) << " Order Item" << "\t\tQuantity\tPrice\t Total"
		 << "\n\t------------------------------------------------------------------------------\n";

	for (int i = 0; i < order_list[order_num - 1].total_items; i++)
	{
		
		cout << "\t" << right << setw(3) << order_list[order_num - 1].cust_items[i].code << "\t"
			 << left << setw(NAME_LEN) << order_list[order_num - 1].cust_items[i].name << "\t\t"
		 	 << right << setw(8) << order_list[order_num - 1].cust_items[i].quantity << "\t"
			 << setw(5) << fixed << setprecision(2) << order_list[order_num - 1].cust_items[i].price << "\t"
			 << right << setw(6) << fixed << setprecision(2) << order_list[order_num - 1].cust_items[i].total_price << endl;
    }
	cout << "\t------------------------------------------------------------------------------\n"
		 << "\t" << left << setw(72) << "Total" << right << setw(6) << fixed << setprecision(2) 
		 << order_list[order_num - 1].cust_table.total_pay << endl; 
	cout << endl;
}

/* 
	Display the customer's bill with total pay and order details
	for waiter references to serve the customers
	Pre:	order_list and order_seq are defined.
			Library iostream is included.
			Library iomanip is included.
			Library ctime is included.
 */
void display_bill(CUSTOMER_ORDER order_list[], int order_seq)
{		
	cout << "\t\tCurrent Order List:\n"
		 << "\n\t\tOrder Number\tTable Number"
		 << "\n\t\t------------------------------\n";
		 
	for (int i = 0; i < order_seq; i++)
		cout << "\t\t " << right << setw(7) << i + 1 << setw(5) << " "
			 << "\t" << right << setw(6) << order_list[i].cust_table.table_num << endl;
	cout << "\t\t------------------------------\n";
	
	int order_num;
	do
	{
		cout << "\n\tPlease enter order number to view bill: ";
		cin >> order_num;
		
		if (order_num <= 0 || order_num > order_seq)
			cout << "\tPlease enter a valid order number shown above.\n";
	} while (order_num <= 0 || order_num > order_seq);
	cout << "\n\n";
	
	cout << "\t\t==================================================================" << endl;
	cout << endl;
	cout << "\t\t\t\t\tK A K I   C O R N E R" << endl;
	cout << "\t\t\t\t\t 1, Jalan Kaki Kecil," << endl;
	cout << "\t\t\t\t\t  Taman Kaki Besar,  " << endl;
	cout << "\t\t\t\t\t 51200, Kuala Lumpur." << endl;
	cout << "\t\t\t\t\t  Tel: 03-9134 1904" << endl;
	cout << endl;
	cout << endl;
	cout << "\t\tServed by Khong Rong En\t\t";
	
	time_t now = time(0);  
	tm* ltm = localtime(&now);  
	
	cout << ltm->tm_hour << ":" << ltm->tm_min << ":" << ltm->tm_sec << setw(15);
	cout << ltm->tm_mday << " / "; 
	cout << 1 + ltm->tm_mon << " / ";   
	cout << 1900 + ltm->tm_year << endl; 
	
	cout << "\t\tTable: " << order_list[order_num - 1].cust_table.table_num << endl;
	cout << "\t\t------------------------------------------------------------------" << endl;
	cout << "\t\tCode\t\tOrder Item\t\tQuantity" << right << setw(17) << "Price" << endl;
	cout << "\t\t------------------------------------------------------------------" << endl;
	
	for (int i = 0; i < order_list[order_num - 1].total_items; i++)
	{
		cout << "\t\t" << right << setw(3) << order_list[order_num - 1].cust_items[i].code << "\t";
		cout << left << setw(NAME_LEN) << order_list[order_num - 1].cust_items[i].name << "\t"; 
		cout << right << setw(8) << order_list[order_num - 1].cust_items[i].quantity;
		cout << fixed << setprecision(2) << setw(17) << order_list[order_num - 1].cust_items[i].total_price << endl;			
	}		
	
	double service_charge = order_list[order_num - 1].cust_table.total_pay * SVCS_CHARGE;
	double gst_charge = order_list[order_num - 1].cust_table.total_pay * GST_CHARGE;
	double grand_total = order_list[order_num - 1].cust_table.total_pay + service_charge + gst_charge;
	
	cout << "\t\t------------------------------------------------------------------" << endl;
	cout << "\t\t" << right << setw(50) << "Sub Total" << fixed << setprecision(2) << setw(15) << order_list[order_num - 1].cust_table.total_pay << endl;
	cout << "\t\t" << right << setw(50) << "Service Charge (10%)" << setprecision(2) << setw(15) << service_charge << endl;
	cout << "\t\t" << right << setw(50) << "GST Charge (6%)" << setprecision(2) << setw(15) << gst_charge << endl; 
	cout << "\t\t------------------------------------------------------------------" << endl;
	cout << "\t\t" << right << setw(50) << "Total" << setprecision(2) << setw(15) << grand_total << endl;
	cout << endl; 
	cout << "\t\t====================Thanks for supporting us!=====================" << endl;
	cout << "\t\t=======================Have a nice day :)=========================" << endl;
	cout << "\n\n";
}


