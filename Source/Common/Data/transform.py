import openpyxl
from configparser import ConfigParser

# 打开xlsx文件
workbook = openpyxl.load_workbook('register_compare_20231222.xlsx')
sheets = workbook.sheetnames
for sheet in sheets:
    wsheet = workbook[sheet]
    iniaddress = wsheet.cell(row=4, column=2).value
    filename = iniaddress + ".ini"
    print(filename)
    oldaddress = 0
    for i in range(11, wsheet.max_row + 1):
        if wsheet.cell(row=i, column=2).value == "":
            break
        # 创建一个新的配置对象
        config = ConfigParser()

        address = wsheet.cell(row=i, column=2).value
        if oldaddress != address:
            # 添加节（section）到配置中
            config.add_section(address)
            config[address]['bit'] = wsheet.cell(row=i, column=3).value
            config[address]['name'] = wsheet.cell(row=i, column=4).value
            config[address]['R/W'] = wsheet.cell(row=i, column=5).value
        else:
            nowconfig = ConfigParser()
            nowconfig.read(filename)
            config[address]['bit'] = "{};{}".format(nowconfig[address]['bit'], wsheet.cell(row=i, column=3).value)
            config[address]['name'] = "{};{}".format(nowconfig[address]['name'], wsheet.cell(row=i, column=4).value)
            config[address]['R/W'] = "{};{}".format(nowconfig[address]['R/W'], wsheet.cell(row=i, column=5).value)

        # 将配置内容写入INI文件
        with open(filename, 'a+') as file:
            config.write(file)
        oldaddress = address
# 关闭xlsx文件
workbook.close()