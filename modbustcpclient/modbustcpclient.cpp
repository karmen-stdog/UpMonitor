#include "modbustcpclient.h"

ModbusTcpClient::ModbusTcpClient(QObject *parent) : QObject(parent)
{

}

ModbusTcpClient::~ModbusTcpClient()
{
    close();
}

bool ModbusTcpClient::connect(const std::string &ip, int port)
{
    close();
    m_ip = ip;
    m_port = port;
    m_ctx=modbus_new_tcp(m_ip.c_str(), m_port);
    if(m_ctx==nullptr){
        return false;
    }

    modbus_set_slave(m_ctx, m_slave);
    modbus_set_response_timeout(m_ctx, 3, 0);
    if(modbus_connect(m_ctx)==-1){
        m_lastError = std::string("连接失败 ") + modbus_strerror(errno);
        modbus_free(m_ctx);
        m_ctx=nullptr;
        return false;
    }
    m_lastError.clear();
    return true;
}

void ModbusTcpClient::close()
{
    if(m_ctx==nullptr){
        return;
    }
    modbus_close(m_ctx);
    modbus_free(m_ctx);
    m_ctx=nullptr;
}

bool ModbusTcpClient::isConnected() const
{
    return m_ctx!=nullptr;
}

std::string ModbusTcpClient::lastError() const
{
    return m_lastError;
}

int ModbusTcpClient::readHoldingRegisters(int addr, int count, std::vector<uint16_t> &out)
{
    out.clear();
    if(!isConnected()){
        if(!connect(m_ip, m_port)){
            return -1;
        }
    }

    int remain = count;
    int currAddr = addr;
    while (remain>0) {
        int batchSize = std::min(m_maxRegSize, remain);
        std::vector<uint16_t> buf(static_cast<size_t>(batchSize));
        int ret = modbus_read_registers(m_ctx, currAddr, batchSize, buf.data());
        if(ret==-1){
            m_lastError = std::string("读取失败: ") + modbus_strerror(errno);
            close();
            return -1;
        }
        out.insert(out.end(), buf.begin(), buf.end());
        remain -= batchSize;
        currAddr += batchSize;
    }
    return static_cast<int>(out.size());
}

