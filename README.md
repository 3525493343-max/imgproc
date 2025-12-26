# imgproc

#### 介绍
第三组程序设计期末大作业（BMP 图像处理工具）

#### 软件架构
- 成员1：龚凤翔 25009300538 Dango-Daikazoku（BMP 读写模块已完成，提供统一图像结构，已接入构建系统）
- 成员2：贾阳东 25049200547 jia-yangdong（图像缩放模块，最近邻缩放已完成，已添加接口和单元测试）
- 成员3：图像旋转
- 成员4：甘益成 25069100081 图像镜像模块 + 命令行解析 + 主入口整合调用，已支持 -h / -v 参数）

#### 使用说明
支持以下操作：
- 缩放：`imgproc -z -m n/l/c <percent> input.bmp output.bmp`
- 旋转：`imgproc -r <degree> input.bmp output.bmp`
- 镜像：`imgproc -m -h/-v input.bmp output.bmp`

成员2当前进度：
- 最近邻插值缩放已完成 `scale_nearest()`
- 统一接口已添加 `scale.h`
- 缩放模块单元测试已就绪 `test_scale.c`
- 其它算法（双线性/三次立方）待完成
