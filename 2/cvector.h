#ifndef CVECTOR_H
#define CVECTOR_H

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iterator>
#include <cstring>
#include <cmath>
#include <vector>
using namespace std;

#define eps 1e-20

class CVector
{
protected:
    double *data;
    size_t size;
    string outputFileName;
    
public:
    CVector();
    CVector(size_t n);
    CVector(size_t n, double value);
    CVector(const CVector& other);
    virtual ~CVector();
    CVector& operator=(const CVector& other);
    CVector* operator+(const CVector& other) const;
    CVector* operator-(const CVector& other) const;
    double operator*(const CVector& other) const;
    CVector* operator*(double scalar) const;
    double& operator[](size_t index);
    const double& operator[](size_t index) const;
    size_t getSize() const;
    int saveToFile(const char *filename) const;
    int loadFromFile(const char *filename);
    void setOutputFileName(const string& name) { outputFileName = name; }
    string getOutputFileName() const { return outputFileName; }
    virtual void print() const;
    virtual int output(const char *FileName = NULL) = 0;
    static int Input(const char *name, vector<CVector*> &v, vector<class CFabric*> &fabric);
    virtual CVector* clone() const = 0;
};

class CVectorRow : public CVector
{
public:
    CVectorRow() : CVector() {}
    CVectorRow(size_t n) : CVector(n) {}
    CVectorRow(size_t n, double value) : CVector(n, value) {}
    virtual ~CVectorRow() { cout << "CVectorRow Destructor" << endl; }
    
    virtual CVector* clone() const
    {
        return new CVectorRow(*this);
    }
    
    virtual int output(const char *FileName = NULL)
    {
        string filename;
        if (FileName != NULL)
            filename = FileName;
        else if (!outputFileName.empty())
            filename = outputFileName;
        else
            return -1;
        
        ofstream out(filename.c_str(), ios::app);
        if (!out.is_open())
            return -1;
        
        for (size_t i = 0; i < size; i++)
        {
            out << data[i];
            if (i < size - 1)
                out << " ";
        }
        out << endl;
        out.close();
        return 0;
    }
    
    virtual void print() const
    {
        cout << "[";
        for (size_t i = 0; i < size; i++)
        {
            cout << data[i];
            if (i < size - 1)
                cout << ", ";
        }
        cout << "]";
    }
};

class CVectorColumn : public CVector
{
public:
    CVectorColumn() : CVector() {}
    CVectorColumn(size_t n) : CVector(n) {}
    CVectorColumn(size_t n, double value) : CVector(n, value) {}
    virtual ~CVectorColumn() { cout << "CVectorColumn Destructor" << endl; }
    
    virtual CVector* clone() const
    {
        return new CVectorColumn(*this);
    }
    
    virtual int output(const char *FileName = NULL)
    {
        string filename;
        if (FileName != NULL)
            filename = FileName;
        else if (!outputFileName.empty())
            filename = outputFileName;
        else
            return -1;
        
        ofstream out(filename.c_str(), ios::app);
        if (!out.is_open())
            return -1;
        
        for (size_t i = 0; i < size; i++)
            out << data[i] << endl;
        
        out.close();
        return 0;
    }
    
    virtual void print() const
    {
        cout << "[";
        for (size_t i = 0; i < size; i++)
        {
            cout << data[i];
            if (i < size - 1)
                cout << ", ";
        }
        cout << "]";
    }
};

class CFabric
{
public:
    virtual ~CFabric() {}
    virtual CVector* Create() = 0;
    virtual void SetData(CVector* vec, const vector<double>& values) = 0;
};

class CFabricRow : public CFabric
{
public:
    virtual CVector* Create()
    {
        return new CVectorRow();
    }
    
    virtual void SetData(CVector* vec, const vector<double>& values)
    {
        CVectorRow* rowVec = dynamic_cast<CVectorRow*>(vec);
        if (rowVec)
        {
            for (size_t i = 0; i < values.size(); i++)
                (*rowVec)[i] = values[i];
        }
    }
};

class CFabricColumn : public CFabric
{
public:
    virtual CVector* Create()
    {
        return new CVectorColumn();
    }
    
    virtual void SetData(CVector* vec, const vector<double>& values)
    {
        CVectorColumn* colVec = dynamic_cast<CVectorColumn*>(vec);
        if (colVec)
        {
            for (size_t i = 0; i < values.size(); i++)
                (*colVec)[i] = values[i];
        }
    }
};

int ParseLine(const string &str, int &type, string &filename, vector<double> &values);

#endif