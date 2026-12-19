#ifndef MODBUSTCPCLIENT_H
#define MODBUSTCPCLIENT_H

#include <QObject>
#include <modbus-tcp.h>
#include <string>
#include <vector>
#include <cstdint>

class ModbusTcpClient : public QObject
{
    Q_OBJECT
public:
    explicit ModbusTcpClient(QObject *parent = nullptr);
    ~ModbusTcpClient();
    bool connect(const std::string &ip, int port);
    void close();
    bool isConnected() const;
    int readHoldingRegisters(int addr, int count, std::vector<uint16_t> &out);
    std::string lastError() const;

signals:

public slots:

private:
    modbus_t *m_ctx = nullptr;
    int m_maxRegSize = 100;
    std::string m_ip;
    int m_port = 502;
    int m_slave = 1;
    std::string m_lastError;
};

#endif // MODBUSTCPCLIENT_H
