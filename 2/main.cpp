#include "cvector.h"

int main()
{
    cout << "========== CVECTOR CLASS TEST ==========" << endl << endl;
    
    cout << "1. CONSTRUCTORS TEST:" << endl;
    cout << "----------------------------------------" << endl;
    CVectorRow v1(5);
    CVectorRow v2(5, 2.5);
    CVectorRow v3(v2);
    
    cout << "v1 (5 zeros): "; v1.print(); cout << endl;
    cout << "v2 (5 twos): "; v2.print(); cout << endl;
    cout << "v3 (copy of v2): "; v3.print(); cout << endl << endl;
    
    cout << "2. ASSIGNMENT OPERATOR TEST:" << endl;
    cout << "----------------------------------------" << endl;
    CVectorRow v4(3);
    v4 = v2;
    cout << "v4 = v2: "; v4.print(); cout << endl << endl;
    
    cout << "3. INDEX OPERATOR TEST:" << endl;
    cout << "----------------------------------------" << endl;
    v1[0] = 1.0; v1[1] = 2.0; v1[2] = 3.0; v1[3] = 4.0; v1[4] = 5.0;
    cout << "v1 after filling: "; v1.print(); cout << endl;
    cout << "v1[2] = " << v1[2] << endl << endl;
    
    cout << "4. ADDITION OPERATOR TEST:" << endl;
    cout << "----------------------------------------" << endl;
    CVector* v5 = v1 + v2;
    cout << "v1 + v2 = "; v5->print(); cout << endl;
    delete v5;
    cout << endl;
    
    cout << "5. SUBTRACTION OPERATOR TEST:" << endl;
    cout << "----------------------------------------" << endl;
    CVector* v6 = v1 - v2;
    cout << "v1 - v2 = "; v6->print(); cout << endl;
    delete v6;
    cout << endl;
    
    cout << "6. DOT PRODUCT TEST:" << endl;
    cout << "----------------------------------------" << endl;
    double scalar = v1 * v2;
    cout << "v1 * v2 = " << scalar << endl << endl;
    
    cout << "7. SCALAR MULTIPLICATION TEST:" << endl;
    cout << "----------------------------------------" << endl;
    CVector* v7 = v1 * 2.0;
    cout << "v1 * 2.0 = "; v7->print(); cout << endl;
    delete v7;
    cout << endl;
    
    cout << "8. FILE SAVE/LOAD TEST:" << endl;
    cout << "----------------------------------------" << endl;
    v1.saveToFile("vector.txt");
    cout << "Vector v1 saved to 'vector.txt'" << endl;
    
    CVectorRow v8;
    v8.loadFromFile("vector.txt");
    cout << "Loaded vector v8: "; v8.print(); cout << endl << endl;
    
    cout << "9. CHILD CLASSES OUTPUT TEST:" << endl;
    cout << "----------------------------------------" << endl;
    
    vector<CVector*> arr;
    
    CVectorRow *vecRow = new CVectorRow(3);
    (*vecRow)[0] = 1.5; (*vecRow)[1] = 2.5; (*vecRow)[2] = 3.5;
    vecRow->setOutputFileName("output_row.txt");
    
    CVectorColumn *vecCol = new CVectorColumn(4);
    (*vecCol)[0] = 10.0; (*vecCol)[1] = 20.0; (*vecCol)[2] = 30.0; (*vecCol)[3] = 40.0;
    vecCol->setOutputFileName("output_column.txt");
    
    arr.push_back(vecRow);
    arr.push_back(vecCol);
    
    cout << "Writing to files:" << endl;
    for (size_t i = 0; i < arr.size(); i++)
    {
        if (arr[i]->output() == 0)
            cout << "  Object " << i+1 << " successfully written" << endl;
        else
            cout << "  Error writing object " << i+1 << endl;
    }
    cout << endl;
    
    cout << "Content of output_row.txt (row output):" << endl;
    ifstream file1("output_row.txt");
    string line;
    while (getline(file1, line))
        cout << "  " << line << endl;
    file1.close();
    
    cout << endl << "Content of output_column.txt (column output):" << endl;
    ifstream file2("output_column.txt");
    while (getline(file2, line))
        cout << "  " << line << endl;
    file2.close();
    cout << endl;
    
    cout << "10. FACTORY PATTERN TEST WITH INPUT METHOD:" << endl;
    cout << "----------------------------------------" << endl;
    
    vector<CFabric*> fabrics;
    fabrics.push_back(new CFabricRow());
    fabrics.push_back(new CFabricColumn());
    
    ofstream testFile("data.txt");
    testFile << "0 test_output.txt 1.1 2.2 3.3 4.4" << endl;
    testFile << "1 test_output2.txt 5.5 6.6 7.7" << endl;
    testFile << "0 test_output3.txt 0.5 1.5 2.5 3.5 4.5" << endl;
    testFile << "1 test_output4.txt 9.9 8.8 7.7 6.6" << endl;
    testFile.close();
    
    cout << "Created data.txt with test data" << endl;
    cout << "Content of data.txt:" << endl;
    ifstream showFile("data.txt");
    while (getline(showFile, line))
        cout << "  " << line << endl;
    showFile.close();
    cout << endl;
    
    vector<CVector*> objects;
    CVector::Input("data.txt", objects, fabrics);
    
    cout << "Objects created: " << objects.size() << endl << endl;
    
    for (size_t i = 0; i < objects.size(); i++)
    {
        cout << "Object " << i+1 << ": ";
        if (dynamic_cast<CVectorRow*>(objects[i]))
            cout << "CVectorRow (row output)";
        else if (dynamic_cast<CVectorColumn*>(objects[i]))
            cout << "CVectorColumn (column output)";
        cout << ", data: ";
        objects[i]->print();
        cout << ", file: " << objects[i]->getOutputFileName() << endl;
    }
    cout << endl;
    
    cout << "Calling output() for all objects:" << endl;
    for (size_t i = 0; i < objects.size(); i++)
    {
        if (objects[i]->output() == 0)
            cout << "  Object " << i+1 << " successfully written to " 
                 << objects[i]->getOutputFileName() << endl;
        else
            cout << "  Error writing object " << i+1 << endl;
    }
    cout << endl;
    
    cout << "Content of test_output.txt (CVectorRow):" << endl;
    ifstream file3("test_output.txt");
    while (getline(file3, line))
        cout << "  " << line << endl;
    file3.close();
    
    cout << endl << "Content of test_output2.txt (CVectorColumn):" << endl;
    ifstream file4("test_output2.txt");
    while (getline(file4, line))
        cout << "  " << line << endl;
    file4.close();
    
    cout << endl << "Content of test_output3.txt (CVectorRow):" << endl;
    ifstream file5("test_output3.txt");
    while (getline(file5, line))
        cout << "  " << line << endl;
    file5.close();
    
    cout << endl << "Content of test_output4.txt (CVectorColumn):" << endl;
    ifstream file6("test_output4.txt");
    while (getline(file6, line))
        cout << "  " << line << endl;
    file6.close();
    cout << endl;
    
    cout << "11. MEMORY CLEANUP:" << endl;
    cout << "----------------------------------------" << endl;
    for (size_t i = 0; i < arr.size(); i++)
        delete arr[i];
    for (size_t i = 0; i < objects.size(); i++)
        delete objects[i];
    for (size_t i = 0; i < fabrics.size(); i++)
        delete fabrics[i];
    
    cout << endl << "========== TEST COMPLETED SUCCESSFULLY ==========" << endl;
    
    return 0;
}