// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

//// 添加服务器目标
//public class ArmerFightServerTarget : TargetRules
//{
//    public ArmerFightServerTarget(TargetInfo Target) : base(Target)
//    {
//        Type = TargetType.Server;
//        DefaultBuildSettings = BuildSettingsVersion.V6;
//        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
//        ExtraModuleNames.AddRange(new string[] { "ArmerFight" });

//        // 服务器优化设置
//        bUseLoggingInShipping = true;
//        GlobalDefinitions.Add("UE_BUILD_SERVER=1");
//    }
//}

// 原本的配置目标
public class ArmerFightTarget : TargetRules
{
	public ArmerFightTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		ExtraModuleNames.Add("ArmerFight");
	}
}
