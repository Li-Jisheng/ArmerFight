项目技术实现文档
1. 核心继承体系重构：AArmerFightCharacter
为了解决模板中 ShooterCharacter（玩家）与 ShooterNPC（敌人）之间存在大量重复逻辑的问题，引入了统一的基类 AArmerFightCharacter，并将大量重复逻辑迁移到基类中。
子类只需要关注特有行为即可（例如玩家的输入绑定）

2. 基础的网络职责分离 (Server/Client Separation)
项目在逻辑层面上实现了初步的服务器与客户端分离。虽然代码处于同一模块，但基本遵循了 UE 的网络架构准则：
•	服务器执行主要的判断逻辑：所有关键逻辑（如伤害计算、阵营加分、存活状态）仅在拥有 HasAuthority() 的服务端执行，防止客户端篡改数据。
•	客户端同步表现：
o	使用 Replication（属性复制）将服务器的状态（如 CurrentHP, bIsDead）同步至各端。
o	利用 OnRep_ 回调函数（如 OnRep_IsDead），在客户端触发昂贵的物理模拟和 UI 更新等，确保服务器不承担不必要的表现开销。

3. 游戏状态同步：ArmerFightGameState
创建了 AArmerFightGameState 类作为全局数据仓库。用于同步计分板和游戏胜负状态。

4. UI 集中管理：ArmerFightUIManager
为了避免 UI 逻辑散落在 PlayerController 或各个 Character 中，项目引入了 UArmerFightUIManager 组件。
•	解耦设计：该组件负责管理 HUD、子弹计数器、生命条和计分板的创建与显示。
•	统一调度：PlayerController 通过此管理器统一分发来自服务器的状态更新，使 UI 的切换与动画逻辑更加清晰易控。

## 📅 更新日志
详细的更新历史请参阅 [CHANGELOG.md](./CHANGELOG.md)。
