#include "cvector.h"

CVector::CVector() : data(NULL), size(0), outputFileName("") {}

CVector::CVector(size_t n) : size(n), outputFileName("")
{
    data = new double[size];
    for (size_t i = 0; i < size; i++)
        data[i] = 0.0;
}

CVector::CVector(size_t n, double value) : size(n), outputFileName("")
{
    data = new double[size];
    for (size_t i = 0; i < size; i++)
        data[i] = value;
}

CVector::CVector(const CVector& other) : size(other.size), outputFileName(other.outputFileName)
{
    data = new double[size];
    for (size_t i = 0; i < size; i++)
        data[i] = other.data[i];
}

CVector::~CVector()
{
    delete[] data;
    cout << "CVector Destructor" << endl;
}

CVector& CVector::operator=(const CVector& other)
{
    if (this != &other)
    {
        delete[] data;
        size = other.size;
        outputFileName = other.outputFileName;
        data = new double[size];
        for (size_t i = 0; i < size; i++)
            data[i] = other.data[i];
    }
    return *this;
}

CVector* CVector::operator+(const CVector& other) const
{
    if (size != other.size)
    {
        throw "Error: Vectors have different sizes!";
    }
    
    CVector* result = this->clone();
    
    for (size_t i = 0; i < size; i++)
        result->data[i] = data[i] + other.data[i];
    
    return result;
}

CVector* CVector::operator-(const CVector& other) const
{
    if (size != other.size)
    {
        throw "Error: Vectors have different sizes!";
    }
    
    CVector* result = this->clone();
    
    for (size_t i = 0; i < size; i++)
        result->data[i] = data[i] - other.data[i];
    
    return result;
}

double CVector::operator*(const CVector& other) const
{
    if (size != other.size)
    {
        throw "Error: Vectors have different sizes!";
    }
    
    double result = 0.0;
    for (size_t i = 0; i < size; i++)
        result += data[i] * other.data[i];
    return result;
}

CVector* CVector::operator*(double scalar) const
{
    CVector* result = this->clone();
    
    for (size_t i = 0; i < size; i++)
        result->data[i] = data[i] * scalar;
    
    return result;
}

double& CVector::operator[](size_t index)
{
    if (index >= size)
        throw "Error: Index out of range!";
    return data[index];
}

const double& CVector::operator[](size_t index) const
{
    if (index >= size)
        throw "Error: Index out of range!";
    return data[index];
}

size_t CVector::getSize() const 
{ 
    return size; 
}

int CVector::saveToFile(const char *filename) const
{
    ofstream out(filename);
    if (!out.is_open())
        return -1;
    
    out << size << endl;
    for (size_t i = 0; i < size; i++)
        out << data[i] << " ";
    out << endl;
    
    out.close();
    return 0;
}

int CVector::loadFromFile(const char *filename)
{
    ifstream in(filename);
    if (!in.is_open())
        return -1;
    
    delete[] data;
    
    in >> size;
    data = new double[size];
    
    for (size_t i = 0; i < size; i++)
        in >> data[i];
    
    in.close();
    return 0;
}

void CVector::print() const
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

int CVector::Input(const char *name, vector<CVector*> &v)
{
    ifstream f(name);
    string str;
    
    while (getline(f, str))
    {
        stringstream ss(str);
        istream_iterator<string> it = ss;
        
        if (it != istream_iterator<string>())
        {
            int type;
            string filename;
            vector<double> values;
            
            type = stod(*it);
            ++it;
            
            if (it != istream_iterator<string>())
            {
                filename = *it;
                ++it;
            }
            
            for (; it != istream_iterator<string>(); ++it)
            {
                values.push_back(stod(*it));
            }
            
            CVector *obj = NULL;
            
            if (fabs(type - 0) < eps)
            {
                CVectorRow *w = new CVectorRow(values.size());
                for (size_t i = 0; i < values.size(); i++)
                    (*w)[i] = values[i];
                w->setOutputFileName(filename);
                obj = w;
            }
            else if (fabs(type - 1) < eps)
            {
                CVectorColumn *w = new CVectorColumn(values.size());
                for (size_t i = 0; i < values.size(); i++)
                    (*w)[i] = values[i];
                w->setOutputFileName(filename);
                obj = w;
            }
            
            if (obj != NULL)
                v.push_back(obj);
        }
    }
    
    return 0;
}

int ParseLine(const string &str, int &type, string &filename, vector<double> &values)
{
    stringstream ss(str);
    istream_iterator<string> it = ss;
    
    if (it == istream_iterator<string>())
        return -1;
    
    type = stod(*it);
    ++it;
    
    if (it == istream_iterator<string>())
        return -1;
    
    filename = *it;
    ++it;
    
    values.clear();
    for (; it != istream_iterator<string>(); ++it)
    {
        values.push_back(stod(*it));
    }
    
    return 0;
}