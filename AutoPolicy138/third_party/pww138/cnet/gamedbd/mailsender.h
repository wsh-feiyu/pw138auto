#ifndef __MAIL_SENDER_H
#define __MAIL_SENDER_H

#include "gmailheader"
#include "gmail"
#include "gmailbox"
namespace GNET
{
	class MailSender
	{
	public:
		static unsigned char NextId(GMailBox& box)
		{
			int size = box.mails.size();
			unsigned char id = 0;
			if(size) 
				id = box.mails[size-1].header.id+1;
			for(GMailVector::iterator it=box.mails.begin(),ie=box.mails.end();it!=ie;it++)
			{
				if(it->header.id==id)
				{
					id++;
					it = box.mails.begin();
				}
			}
			return id;
		}

		static int Send(StorageEnv::Storage * pmailbox, GMailHeader& header,GRoleInventory& inv, 
			unsigned int money, StorageEnv::Transaction& txn)
		{
			Marshal::OctetsStream key, value;
			GMailBox box;
			time_t now = Timer::GetTime();
			GMail mail;
			mail.attach_money = 0;
			mail.attach_obj = inv;
			key << header.receiver;
			if(pmailbox->find(key,value,txn))
				value >> box;
			else
				box.timestamp = now;
			if(box.mails.size()>100)
			{
				Log::log( LOG_ERR, "Send mail failed:src=%d:dst=%d:mid=%d:size=%d:money=%d:item=%d:count=%d:pos=%d",
				   	header.sender, header.receiver, header.id, 0, 0, mail.attach_obj.id, 
					mail.attach_obj.count, 0);
				return -1;
			}
			header.id = NextId(box);
			header.attribute = (1<<_MA_UNREAD); 
			header.send_time = now;
			if(inv.count>0)
			{
				mail.attach_obj = inv;
				header.attribute ^= (1<<_MA_ATTACH_OBJ);
			}
			if(money>0)
			{
				mail.attach_money = money;
				header.attribute ^= (1<<_MA_ATTACH_MONEY);
			}
							
			Log::formatlog("mail","type=send:src=%d:dst=%d:mid=%d:size=%d:money=%d:item=%d:count=%d:pos=%d",
				   	header.sender, header.receiver, header.id, 0, 0, mail.attach_obj.id, 
					mail.attach_obj.count, 0);

			mail.header = header;
			mail.header.receiver = now;
			box.mails.push_back(mail);
			pmailbox->insert( key, Marshal::OctetsStream()<<box, txn );
			return 0;
		}

		static int Send(StorageEnv::Storage * pmailbox,GMailHeader& header,unsigned int money, StorageEnv::Transaction& txn)
		{
			Marshal::OctetsStream key, value;
			GMailBox box;
			time_t now = Timer::GetTime();
			GMail mail;
			mail.attach_money = money;
			mail.attach_obj.id = 0;
			mail.attach_obj.count = 0;
			mail.attach_obj.pos = -1;
			key << header.receiver;
			if(pmailbox->find(key,value,txn))
				value >> box;
			else
				box.timestamp = now;
			if(box.mails.size()>100)
			{
				Log::log( LOG_ERR,"Send mail failed:src=%d:dst=%d:mid=%d:size=%d:money=%d:item=%d:count=%d:pos=%d",
				   	header.sender, header.receiver, header.id, 0, money, 0, 0, -1);
				return -1;
			}
			header.id = NextId(box);
			header.attribute = (1<<_MA_UNREAD); 
			header.send_time = now;
			if(money>0)
			{
				mail.attach_money = money;
				header.attribute ^= (1<<_MA_ATTACH_MONEY);
			}
			Log::formatlog("mail","type=send:src=%d:dst=%d:mid=%d:size=%d:money=%d:item=%d:count=%d:pos=%d",
				   	header.sender, header.receiver, header.id, 0, money, 0, 0, -1);
			mail.header = header;
			mail.header.receiver = now;
			box.mails.push_back(mail);
			pmailbox->insert( key, Marshal::OctetsStream()<<box, txn );
			return 0;
		}

		static int SendMaster(StorageEnv::Storage * pmailbox,StorageEnv::Storage * pinfo,GMailHeader& header, 
			unsigned int fid, unsigned int money, StorageEnv::Transaction& txn)
		{
			Marshal::OctetsStream key, value;
			GMailBox box;
			time_t now = Timer::GetTime();
			GMail mail;
			GFactionInfo info;
			if( pinfo->find( Marshal::OctetsStream()<<fid, value, txn ) )
				value >> info;
			else 
				return -1;
			int roleid = info.master.rid;

			if(!roleid)
				return -1;

			header.receiver = roleid;
			mail.attach_money = 0;
			key << header.receiver;
			value.clear();
			if(pmailbox->find(key,value,txn))
				value >> box;
			else
				box.timestamp = now;
			if(box.mails.size()>100)
			{
				Log::log( LOG_ERR,"Send mail failed:src=%d:dst=%d:mid=%d:size=%d:money=%d:item=%d:count=%d:pos=%d",
					fid, header.sender, header.receiver, header.id, 0, money, mail.attach_obj.id, mail.attach_obj.count, 0);
				return -1;
			}
			header.id = NextId(box);
			header.attribute = (1<<_MA_UNREAD); 
			header.send_time = now;
			if(money>0)
			{
				mail.attach_money = money;
				header.attribute ^= (1<<_MA_ATTACH_MONEY);
			}
							
			Log::formatlog("battlemail","faction=%d:src=%d:dst=%d:mid=%d:size=%d:money=%d:item=%d:count=%d:pos=%d",
					fid, header.sender, header.receiver, header.id, 0, money, mail.attach_obj.id, mail.attach_obj.count, 0);

			mail.header = header;
			mail.header.receiver = now;
			box.mails.push_back(mail);
			pmailbox->insert( key, Marshal::OctetsStream()<<box, txn );
			return 0;
		}

		static int SendMaster(StorageEnv::Storage * pmailbox, StorageEnv::Storage * pinfo, GMailHeader& header,
			unsigned int fid,GRoleInventory& inv,unsigned int money,StorageEnv::Transaction& txn)
		{
			Marshal::OctetsStream key, value;
			GMailBox box;
			time_t now = Timer::GetTime();
			GMail mail;
			GFactionInfo info;
			if( pinfo->find( Marshal::OctetsStream()<<fid, value, txn ) )
				value >> info;
			else 
				return -1;
			int roleid = info.master.rid;

			if(!roleid)
				return -1;

			header.receiver = roleid;
			mail.attach_money = 0;
			mail.attach_obj=inv;
			key << header.receiver;
			value.clear();
			if(pmailbox->find(key,value,txn))
				value >> box;
			else
				box.timestamp = now;
			if(box.mails.size()>100)
			{
				Log::log( LOG_ERR, "Send mail failed:src=%d:dst=%d:mid=%d:size=%d:money=%d:item=%d:count=%d:pos=%d",
					fid, header.sender, header.receiver, header.id, 0, money, mail.attach_obj.id, 
					mail.attach_obj.count, 0);
				return -1;
			}
			header.id = NextId(box);
			header.attribute = (1<<_MA_UNREAD); 
			header.send_time = now;
			if(inv.count>0)
			{
				mail.attach_obj=inv;
				header.attribute ^= (1<<_MA_ATTACH_OBJ);
			}
			if(money>0)
			{
				mail.attach_money = money;
				header.attribute ^= (1<<_MA_ATTACH_MONEY);
			}
						
			Log::formatlog("battlemail", "faction=%d:src=%d:dst=%d:mid=%d:size=%d:money=%d:item=%d:count=%d:pos=%d",
					fid, header.sender, header.receiver, header.id, 0, money, mail.attach_obj.id, 
					mail.attach_obj.count, 0);

			mail.header = header;
			mail.header.receiver = now;
			box.mails.push_back(mail);
			pmailbox->insert( key, Marshal::OctetsStream()<<box, txn );
			return 0;
		}
	};
};
#endif
